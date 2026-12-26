[English](README.md) | [Русский](README.ru.md)

# `bys::find`

Implement linear search in [include/bys/find.hpp](include/bys/find.hpp).

- [`std::find` on cppreference](https://en.cppreference.com/cpp/algorithm/find)
- [`std::find` in the C++20 draft standard](https://timsong-cpp.github.io/cppwp/n4861/alg.find)

**Input.** Two input iterators `first` and `last` defining the range `[first, last)`, and a value to find.

**Output.** An iterator to the first element for which `*iterator == value` is true, or `last` if no element matches.

## Build and run tests

Test your implementation stage by stage from the project root.

1. Basic search, including empty ranges, missing values and the first match.
2. Const elements, single-pass iterators and heterogeneous comparisons.
3. Constant expressions and the comparison bound.

```sh
./bys test find 1
./bys test find 2
./bys test find 3
```

Run `./bys test find` to test all stages.
