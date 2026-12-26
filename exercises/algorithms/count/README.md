[English](README.md) | [Русский](README.ru.md)

# `bys::count`

Implement counting in [include/bys/count.hpp](include/bys/count.hpp).

- [`std::count` on cppreference](https://en.cppreference.com/cpp/algorithm/count)
- [`std::count` in the C++20 draft standard](https://timsong-cpp.github.io/cppwp/n4861/alg.count)

**Input.** Two input iterators `first` and `last` defining the range `[first, last)`, and a value to count.

**Output.** The number of elements for which `*iterator == value` is true, returned as the iterator's `difference_type`.

## Build and run tests

Test your implementation stage by stage from the project root.

1. Count matching elements within an empty or non-empty range.
2. Support const elements, single-pass iterators, heterogeneous values and the iterator difference type.
3. Support constant expressions and the exact comparison count.

```sh
./bys list count
./bys test count 1
```

Run `./bys test count` to test all stages.
