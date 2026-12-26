"""Read and validate the exercise catalog for both CMake and the CLI."""

from dataclasses import dataclass
from pathlib import Path, PurePosixPath
import re
import tomllib


class CatalogError(ValueError):
    """Invalid exercise metadata."""


@dataclass(frozen=True)
class Stage:
    name: str
    tests: tuple[str, ...]
    description: str = ""


@dataclass(frozen=True)
class Reference:
    header: str = ""
    aliases: tuple[str, ...] = ()
    file: str = ""


@dataclass(frozen=True)
class Exercise:
    path: str
    reference: Reference
    stages: tuple[Stage, ...]

    @property
    def name(self):
        return self.path.split("/")[-1]


def read_toml(path):
    try:
        with path.open("rb") as stream:
            return tomllib.load(stream)
    except (OSError, tomllib.TOMLDecodeError) as error:
        raise CatalogError(f"{path}: {error}") from error


def fields(table, allowed, context):
    if not isinstance(table, dict):
        raise CatalogError(f"{context}: expected a table")
    unknown = table.keys() - set(allowed)
    if unknown:
        raise CatalogError(f"{context}: unknown fields: {', '.join(sorted(unknown))}")


def string(value, context):
    if not isinstance(value, str) or not value.strip():
        raise CatalogError(f"{context}: expected a non-empty string")
    return value


def array(value, context):
    if not isinstance(value, list):
        raise CatalogError(f"{context}: expected an array")
    return value


def relative_path(value, context):
    value = string(value, context)
    path = PurePosixPath(value)
    if (not re.fullmatch(r"[a-zA-Z0-9_./+-]+", value)
            or path.is_absolute() or ".." in path.parts
            or path.as_posix() != value or value == "."):
        raise CatalogError(f"{context}: expected a normalized relative path: {value}")
    return value


def existing_file(base, value, context):
    value = relative_path(value, context)
    file = base / value
    if not file.resolve().is_relative_to(base.resolve()) or not file.is_file():
        raise CatalogError(f"{context}: file missing or outside its directory: {file}")
    return value


def read_reference(table, base, context):
    fields(table, ("header", "aliases", "file"), context)
    if ("header" in table) == ("file" in table):
        raise CatalogError(f"{context}: specify exactly one of header or file")
    if "file" in table:
        if "aliases" in table:
            raise CatalogError(f"{context}: aliases require a standard header")
        return Reference(file=(base / existing_file(base, table["file"], context)).as_posix())
    header = relative_path(table["header"], f"{context}.header")
    aliases = array(table.get("aliases", []), f"{context}.aliases")
    if any(not isinstance(alias, str) or not re.fullmatch(r"[a-zA-Z_]\w*", alias, re.ASCII)
           for alias in aliases) or len(set(aliases)) != len(aliases):
        raise CatalogError(f"{context}: aliases must be unique C++ identifiers")
    return Reference(header, tuple(aliases))


def read_exercise(path, exercises):
    data = read_toml(path)
    fields(data, ("reference", "stage"), path)
    directory = path.parent
    reference = read_reference(data.get("reference"), directory, f"{path}: reference")
    stages = []
    used_tests = set()
    for number, stage in enumerate(array(data.get("stage"), f"{path}: stage"), 1):
        context = f"{path}: stage {number}"
        fields(stage, ("name", "description", "tests"), context)
        name = string(stage.get("name"), f"{context}.name")
        description = stage.get("description", "")
        if not isinstance(description, str):
            raise CatalogError(f"{context}.description: expected a string")
        tests = []
        for source in array(stage.get("tests"), f"{context}.tests"):
            source = existing_file(directory / "tests", source, context)
            if not source.endswith(".cpp"):
                raise CatalogError(f"{context}: test source must end in .cpp: {source}")
            resolved = (directory / "tests" / source).resolve()
            if resolved in used_tests:
                raise CatalogError(f"{context}: test source already assigned: {source}")
            used_tests.add(resolved)
            tests.append(source)
        if not tests:
            raise CatalogError(f"{context}: at least one test source is required")
        stages.append(Stage(name, tuple(tests), description))
    if not stages:
        raise CatalogError(f"{path}: at least one stage is required")
    return Exercise(directory.relative_to(exercises).as_posix(), reference, tuple(stages))


def load_catalog(root):
    exercises = root.resolve() / "exercises"
    catalog = [
        read_exercise(manifest, exercises)
        for manifest in sorted(exercises.glob("*/*/exercise.toml"))
    ]
    names = set()
    for exercise in catalog:
        if not re.fullmatch(r"[a-z][a-z0-9_]*/[a-z][a-z0-9_]*", exercise.path):
            raise CatalogError(f"Invalid exercise path: {exercise.path} (expected topic/name)")
        if exercise.name in names:
            raise CatalogError(f"Duplicate exercise name: {exercise.name}")
        names.add(exercise.name)
        if exercise.name in exercise.reference.aliases:
            raise CatalogError(f"{exercise.path}: reference aliases repeat the exercise name")
        existing_file(exercises, f"{exercise.path}/include/bys/{exercise.name}.hpp", exercise.path)
    return catalog
