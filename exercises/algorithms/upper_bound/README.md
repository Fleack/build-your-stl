[English](README.md) | [Русский](README.ru.md)

# `bys::upper_bound`

Implement both classic `upper_bound` overloads in [include/bys/upper_bound.hpp](include/bys/upper_bound.hpp).

- [`std::upper_bound` on cppreference](https://en.cppreference.com/cpp/algorithm/upper_bound)
- [`std::upper_bound` in the C++20 draft standard](https://timsong-cpp.github.io/cppwp/n4861/upper.bound)

**Input.** Two forward iterators `first` and `last`, a search value, and, in the second overload, a comparator `comp`. In `[first, last)`, all elements for which `std::less<>{}(value, element)` or `comp(value, element)` is false precede those for which it is true.

**Output.** An iterator to the first element for which the comparison is true, or `last` if there is no such element.

## Build and run tests

Test your implementation stage by stage from the project root.

1. Find the upper bound in partitioned ranges and subranges.
2. Support forward iterators and proxy references.
3. Support custom comparators, heterogeneous noncopyable keys and comparator exceptions.
4. Support constant expressions and logarithmic comparison bounds.

```sh
./bys list upper_bound
./bys test upper_bound 1
```

Run `./bys test upper_bound` to test all stages.
