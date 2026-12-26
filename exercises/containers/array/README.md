[English](README.md) | [Русский](README.ru.md)

# `bys::array`

Implement the C++20 fixed-size container in [include/bys/array.hpp](include/bys/array.hpp).

- [`std::array` on cppreference](https://en.cppreference.com/cpp/container/array)
- [`std::array` in the C++20 draft standard](https://timsong-cpp.github.io/cppwp/n4861/array)

**Input.** An element type `T`, a compile-time size `N` that may be zero, and up to `N` initializers.

**Result.** An aggregate `bys::array<T, N>` that stores exactly `N` elements contiguously. Match the C++20 member types and operations for capacity, element access, iteration, `fill`, and `swap`. Include deduction, comparisons, the free `bys::swap` and `bys::to_array` functions, and tuple support through `bys::get`, `std::tuple_size`, and `std::tuple_element`.

## Build and run tests

Test your implementation stage by stage from the project root.

1. Support aggregate initialization, element types, data access and bounds checking.
2. Support contiguous and reverse iterators, algorithms and zero-sized arrays.
3. Support value copying, moving, filling, swapping and swap exception behavior.
4. Support equality and lexicographic three-way comparisons.
5. Support deduction, get, structured bindings and to_array.
6. Support structural arrays, constant expressions and noexcept requirements.

```sh
./bys list array
./bys test array 1
```

Run `./bys test array` to test all stages.
