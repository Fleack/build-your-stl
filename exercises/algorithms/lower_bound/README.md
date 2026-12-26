[English](README.md) | [Русский](README.ru.md)

# `bys::lower_bound`

Implement both classic `lower_bound` overloads in [include/bys/lower_bound.hpp](include/bys/lower_bound.hpp).

- [`std::lower_bound` on cppreference](https://en.cppreference.com/cpp/algorithm/lower_bound)
- [`std::lower_bound` in the C++20 draft standard](https://timsong-cpp.github.io/cppwp/n4861/lower.bound)

**Input.** Two forward iterators `first` and `last`, a search value, and, in the second overload, a comparator `comp`. The range `[first, last)` is partitioned by `std::less<>{}(element, value)` or `comp(element, value)`: all elements for which the comparison is true precede those for which it is false.

**Output.** An iterator to the first element for which the comparison is false, or `last` if it is true for every element.

## Build and run tests

Test your implementation stage by stage from the project root.

1. Find the lower bound in partitioned ranges and subranges.
2. Support forward, bidirectional and random-access iterators, including proxy references.
3. Support custom comparators, heterogeneous noncopyable elements and keys, pointer ordering and comparison exceptions.
4. Support constant expressions, logarithmic comparison bounds and iterator movement bounds.

```sh
./bys list lower_bound
./bys test lower_bound 1
```

Run `./bys test lower_bound` to test all stages.
