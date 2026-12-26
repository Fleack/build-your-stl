[English](exercises.md) | [Русский](exercises.ru.md)

# Exercise infrastructure

## Structure

Exercises are discovered under `exercises/<topic>/<name>/exercise.toml`. Names must be unique across topics. Use lowercase letters, digits and underscores (starting with a letter). Keep the starter header in `include/bys/<name>.hpp` and test sources in `tests/`. CMake generates a single exercise catalog in the build directory. No exercise-level CMake file is needed.

For example, the `find` manifest:

```toml
[reference]
header = "algorithm"

[[stage]]
name = "Basic search"
description = "Find the first match within the given range, including empty ranges and missing values."
test = "basic.cpp"

[[stage]]
name = "Generic iterators and values"
description = "Support const elements, single-pass iterators and heterogeneous comparisons."
test = "iterators.cpp"

[[stage]]
name = "Standard compliance"
description = "Support constant expressions and the required comparison bound."
test = "compliance.cpp"
```

The standard header must provide the exercise's name. If the tests use other standard-library symbols, list them in `aliases`, for example `aliases = ["swap", "get"]` for `array`. For an exercise without a standard-library equivalent or when a compatibility adapter is required, use `[reference]` with `file = "reference.hpp"` instead. The referenced file must be inside the exercise directory.

Stage numbers start at 1 and follow the order of the TOML array. Each stage specifies one C++ test source in `test`, relative to `tests/`. A source may appear only once. Use simple relative paths with letters, digits, underscores, dots, slashes, plus or minus signs.

Describe the requirements in the README and optionally in the stage's `description`. Tests in earlier stages must still compile and pass in subsequent stages. Organize test names and files by the behaviors they cover.

## Running tests

```sh
./bys list
./bys list find
./bys test find 1
./bys test find 2
./bys test find
```

Each stage builds and runs its own and all earlier tests. Future test sources are not built. The final stage and `all` run the same suite. Use `--build-dir` to choose another CMake build directory when needed. The CLI requires Python 3.11 or later and uses the standard library only.

For IDEs that support CMake, each stage has an automatically generated run target named `<name>_stage_<number>` and an executable named `<name>_stage_<number>_tests`.

Run `./bys check` to check all stages against reference implementations and run the framework self-tests. Run the infrastructure tests with `python3 -m unittest discover -s tools/tests -v`.

The reference report contains one cumulative test per exercise, for example `exercise.find`. Only the final stage executable is built and run by default in reference mode, so each test runs once. Earlier stage targets remain available for explicit builds.
