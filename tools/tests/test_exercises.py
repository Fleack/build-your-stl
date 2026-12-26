"""Checks for catalog validation and cumulative build behavior."""

import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

from exercise_catalog import CatalogError, load_catalog
from generate_exercises import generate


MANIFEST = """[reference]
file = "reference.hpp"

[[stage]]
name = "Basic"
test = "basic.cpp"

[[stage]]
name = "Advanced"
description = "Additional API"
test = "advanced.cpp"
"""


def write(path, content):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")


class CatalogTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.exercise = self.root / "exercises" / "example" / "sample"
        write(self.exercise / "exercise.toml", MANIFEST)
        write(self.exercise / "tests" / "basic.cpp", "")
        write(self.exercise / "tests" / "advanced.cpp", "")
        write(self.exercise / "include" / "bys" / "sample.hpp", "")
        write(self.exercise / "reference.hpp", "")

    def test_reads_stages_in_order(self):
        exercise, = load_catalog(self.root)
        self.assertEqual(exercise.path, "example/sample")
        self.assertEqual([stage.test for stage in exercise.stages],
                         ["basic.cpp", "advanced.cpp"])
        self.assertEqual(exercise.stages[1].description, "Additional API")
        self.assertIn("bys_add_stage", generate(self.root))

    def test_bad_metadata(self):
        cases = {
            "duplicate file": MANIFEST.replace("advanced.cpp", "basic.cpp"),
            "missing file": MANIFEST.replace("advanced.cpp", "missing.cpp"),
            "outside tests": MANIFEST.replace("advanced.cpp", "../reference.hpp"),
            "empty stage": MANIFEST.replace('"advanced.cpp"', '""'),
            "multiple files": MANIFEST.replace('"advanced.cpp"', '["advanced.cpp", "basic.cpp"]'),
            "unknown field": MANIFEST.replace("description =", "typo ="),
            "bad reference": MANIFEST.replace('file = "reference.hpp"', ""),
            "duplicate reference types": MANIFEST.replace(
                'file = "reference.hpp"', 'file = "reference.hpp"\nheader = "vector"'),
        }
        for label, content in cases.items():
            with self.subTest(label=label):
                write(self.exercise / "exercise.toml", content)
                with self.assertRaises(CatalogError):
                    load_catalog(self.root)

    def test_duplicate_exercise_name(self):
        shutil.copytree(self.exercise, self.root / "exercises" / "other" / "sample")
        with self.assertRaisesRegex(CatalogError, "Duplicate exercise name"):
            load_catalog(self.root)

    def test_existing_catalog(self):
        catalog = load_catalog(ROOT)
        exercises = ROOT / "exercises"
        directories = {
            tests.parent.relative_to(exercises).as_posix()
            for tests in exercises.glob("*/*/tests")
        }
        self.assertEqual({exercise.path for exercise in catalog}, directories)
        for exercise in catalog:
            tests = exercises / exercise.path / "tests"
            actual_sources = {source.relative_to(tests).as_posix() for source in tests.rglob("*.cpp")}
            configured_sources = {stage.test for stage in exercise.stages}
            with self.subTest(exercise=exercise.name):
                self.assertEqual(configured_sources, actual_sources)


class IntegrationTests(unittest.TestCase):
    def test_cumulative_stages_and_reference_build(self):
        (ROOT / "out").mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(dir=ROOT / "out") as directory:
            root = Path(directory)
            shutil.copy(ROOT / "CMakeLists.txt", root)
            shutil.copy(ROOT / "bys", root)
            shutil.copytree(ROOT / "tools", root / "tools", ignore=shutil.ignore_patterns(
                "__pycache__", "tests"))
            shutil.copytree(ROOT / "infrastructure", root / "infrastructure")
            for file in ("CMakeLists.txt", "AddBysExercise.cmake"):
                write(root / "exercises" / file, (ROOT / "exercises" / file).read_text(encoding="utf-8"))
            shutil.copytree(ROOT / "exercises" / "reference", root / "exercises" / "reference")

            exercise = root / "exercises" / "example" / "sample"
            header = exercise / "include" / "bys" / "sample.hpp"
            partial = "#pragma once\nnamespace bys { inline int basic() { return 1; } }\n"
            complete = partial + "namespace bys { inline int advanced() { return 2; } }\n"
            write(header, partial)
            write(exercise / "reference.hpp", complete)
            write(exercise / "exercise.toml", MANIFEST)
            write(exercise / "tests" / "basic.cpp", """
#include <bys/sample.hpp>
#include <bys/test/test.hpp>
TEST_CASE("sample.basic") { CHECK(bys::basic() == 1); }
""")
            write(exercise / "tests" / "advanced.cpp", """
#include <bys/sample.hpp>
#include <bys/test/test.hpp>
TEST_CASE("sample.advanced") { CHECK(bys::advanced() == 2); }
""")
            env = dict(os.environ, CMAKE_GENERATOR="Ninja")

            def command(*args, success=True):
                result = subprocess.run(
                    args, cwd=root, env=env, text=True, stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT, errors="replace", timeout=180,
                )
                if success:
                    self.assertEqual(result.returncode, 0, result.stdout)
                else:
                    self.assertNotEqual(result.returncode, 0, result.stdout)
                return result.stdout

            cli = (sys.executable, str(root / "bys"))
            self.assertIn("Additional API", command(*cli, "list", "sample"))
            self.assertIn("Invalid stage", command(*cli, "test", "sample", "3", success=False))
            output = command(*cli, "test", "sample", "1")
            self.assertIn("[PASS] sample.basic", output)
            self.assertNotIn("sample.advanced", output)
            self.assertIn("Next: ./bys test sample 2", output)
            self.assertIn("advanced", command(*cli, "test", "sample", success=False))

            write(header, complete.replace("return 2", "return 3"))
            output = command(*cli, "test", "sample", "2", success=False)
            self.assertIn("[PASS] sample.basic", output)
            self.assertIn("[FAIL] sample.advanced", output)

            write(header, complete)
            output = command(*cli, "test", "sample", "2")
            self.assertIn("[PASS] sample.basic", output)
            self.assertIn("[PASS] sample.advanced", output)
            self.assertIn("[PASS] sample.advanced", command(*cli, "test", "sample", "all"))

            # A reference build must work even with an incomplete student solution.
            write(header, partial)
            output = command(*cli, "check")
            self.assertIn("exercise.sample", output)
            self.assertIn("framework.unit", output)
            self.assertIn("100% tests passed", output)
            reference_output = command("ctest", "--test-dir", str(root / "out" / "reference"),
                                       "-C", "Debug", "-V", "-R", r"^exercise\.sample$")
            self.assertEqual(reference_output.count("[PASS] sample.basic"), 1)
            self.assertEqual(reference_output.count("[PASS] sample.advanced"), 1)
            self.assertIn("Tests: 2 passed, 0 failed", reference_output)
            self.assertIn("Total Tests: 1", command(
                "ctest", "--test-dir", str(root / "out" / "reference"),
                "-C", "Debug", "-N", "-R", r"^exercise\.sample"))

            # Explicit stage targets remain cumulative even in a reference build.
            output = command("cmake", "--build", str(root / "out" / "reference"),
                             "--config", "Debug", "--target", "sample_stage_1")
            self.assertIn("[PASS] sample.basic", output)
            self.assertNotIn("sample.advanced", output)
            output = command("cmake", "--build", str(root / "out" / "reference"),
                             "--config", "Debug", "--target", "sample_stage_2")
            self.assertIn("[PASS] sample.basic", output)
            self.assertIn("[PASS] sample.advanced", output)

            # An edited manifest must take effect in the IDE/direct CMake build
            # without a manual configure step.
            write(header, complete)
            write(exercise / "tests" / "extra.cpp", """
#include <bys/sample.hpp>
#include <bys/test/test.hpp>
TEST_CASE("sample.extra") { CHECK(bys::basic() == 1); }
""")
            write(exercise / "exercise.toml", MANIFEST + """
[[stage]]
name = "Extra"
test = "extra.cpp"
""")
            output = command("cmake", "--build", str(root / "out" / "bys"),
                             "--target", "sample_stage_2")
            self.assertNotIn("sample.extra", output)
            output = command("cmake", "--build", str(root / "out" / "bys"),
                             "--target", "sample_stage_3")
            self.assertIn("[PASS] sample.extra", output)
            self.assertIn("[PASS] sample.basic", output)
            self.assertIn("[PASS] sample.advanced", output)
            output = command(*cli, "check")
            self.assertIn("exercise.sample", output)
            reference_output = command("ctest", "--test-dir", str(root / "out" / "reference"),
                                       "-C", "Debug", "-V", "-R", r"^exercise\.sample$")
            for name in ("basic", "advanced", "extra"):
                self.assertEqual(reference_output.count(f"[PASS] sample.{name}"), 1)
            self.assertIn("Tests: 3 passed, 0 failed", reference_output)

            # Duplicate test names from different stages must still fail CI.
            write(exercise / "tests" / "extra.cpp", """
#include <bys/sample.hpp>
#include <bys/test/test.hpp>
TEST_CASE("sample.basic") { CHECK(bys::basic() == 1); }
""")
            output = command(*cli, "check", success=False)
            self.assertIn("duplicate test name: sample.basic", output)


if __name__ == "__main__":
    unittest.main()
