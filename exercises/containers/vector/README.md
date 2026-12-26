[English](README.md) | [Русский](README.ru.md)

# `bys::vector`

Implement the primary C++20 `vector` template in [include/bys/vector.hpp](include/bys/vector.hpp). The packed `vector<bool>` specialization is outside the scope of this exercise.

- [`std::vector` on cppreference](https://en.cppreference.com/cpp/container/vector)
- [`std::vector` in the C++20 draft standard](https://timsong-cpp.github.io/cppwp/n4861/vector)

**Input.** An element type `T`, an optional allocator type, and initial elements given as a count, a count and value, an iterator range, or an initializer list. A vector can also start empty or be copied or moved from another vector.

**Result.** A resizable container that owns a contiguous sequence. Match the C++20 member types, deduction, construction, assignment, element access, iteration, capacity, modifiers, allocator behavior and comparisons. Provide the free functions `bys::swap`, `bys::erase` and `bys::erase_if`.

## Build and run tests

Test your implementation stage by stage from the project root.

1. Support basic construction, element access and size and capacity queries for int elements.
2. Support iterator types, reverse iteration, deduction, range construction and assignment.
3. Support independent copies of nontrivial values and lexicographic comparisons.
4. Support reserve, shrink_to_fit, resize, clear, append and max_size.
5. Support insertion and removal overloads, emplace, aliasing and swap.
6. Support nontrivial, move-only, over-aligned and incomplete element types.
7. Support custom allocator construction, selection, propagation and unequal allocator moves.
8. Roll back failed construction, growth and allocations and reject excessive capacity.
9. Support constant expressions and amortized growth.

```sh
./bys list vector
./bys test vector 1
```

Run `./bys test vector` to test all stages.
