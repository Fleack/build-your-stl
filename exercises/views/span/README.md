[English](README.md) | [Русский](README.ru.md)

# `bys::span`

Implement the C++20 `span` in [include/bys/span.hpp](include/bys/span.hpp).

- [`std::span` on cppreference](https://en.cppreference.com/cpp/container/span)
- [`std::span` in the C++20 draft standard](https://timsong-cpp.github.io/cppwp/n4861/views.span)
- [C++20 correction for views with a fixed extent (P2325R3)](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2021/p2325r3.html)

**Input.** An element type, a fixed extent or `bys::dynamic_extent`, and a contiguous sequence supplied as an array, a sized range, another span, or an iterator with a count or a sized sentinel.

**Result.** A view that refers to the original elements without owning them. Match C++20 construction, deduction, conversions, element access, iteration, size queries and subviews. Support the ranges concepts `view` and `borrowed_range`, and provide `bys::as_bytes` and `bys::as_writable_bytes`.

## Build and run tests

Test your implementation stage by stage from the project root.

1. Support empty dynamic views, element access and non-owning copy and rebinding.
2. Support static extent, array deduction, iterator and sentinel construction, conversions and constexpr access.
3. Support constrained range construction, C++20 range concepts and borrowed range behavior.
4. Support runtime and compile-time first, last and subspan views.
5. Support read-only and writable byte views with correct extent and qualifications.

```sh
./bys list span
./bys test span 1
```

Run `./bys test span` to test all stages.
