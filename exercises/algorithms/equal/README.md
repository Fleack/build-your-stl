[English](README.md) | [Русский](README.ru.md)

# `bys::equal`

Implement element-by-element comparison of two ranges in [include/bys/equal.hpp](include/bys/equal.hpp).

- [`std::equal` on cppreference](https://en.cppreference.com/cpp/algorithm/equal)
- [`std::equal` in the C++20 draft standard](https://timsong-cpp.github.io/cppwp/n4861/alg.equal)

**Input.** Four input iterators `first1`, `last1`, `first2`, and `last2` defining the ranges `[first1, last1)` and `[first2, last2)`.

**Output.** `true` if the ranges have the same length and every pair of corresponding elements compares equal with `==`. Otherwise, `false`.

## Build and run tests

Test your implementation stage by stage from the project root.

1. Compare bounded ranges, including empty ranges and mismatches.
2. Compare ranges of different iterator categories and single-pass input ranges.
3. Support constant expressions and comparison bounds, including unequal range lengths.

```sh
./bys list equal
./bys test equal 1
```

Run `./bys test equal` to test all stages.
