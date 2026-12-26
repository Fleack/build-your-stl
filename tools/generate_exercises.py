"""Generate CMake declarations from the shared exercise catalog."""

import argparse
from pathlib import Path
import sys

from exercise_catalog import CatalogError, load_catalog


def quote(value):
    # Bracket arguments preserve literal paths, including spaces and dollar signs.
    value = str(value)
    delimiter = "="
    while f"]{delimiter}]" in value:
        delimiter += "="
    return f"[{delimiter}[{value}]{delimiter}]"


def call(function, *values):
    return f"{function}({' '.join(quote(value) for value in values)})"


def generate(root):
    lines = ["# Generated from exercise metadata. Do not edit."]
    for exercise in load_catalog(root):
        reference = exercise.reference
        lines.append(call(
            "bys_add_exercise",
            exercise.path, reference.header, reference.file, *reference.aliases
        ))
        for number, stage in enumerate(exercise.stages, 1):
            lines.append(call(
                "bys_add_stage", exercise.path, number, stage.test, len(exercise.stages)
            ))
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        args.output.write_text(generate(args.root), encoding="utf-8")
    except (CatalogError, OSError) as error:
        print(f"Error: {error}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
