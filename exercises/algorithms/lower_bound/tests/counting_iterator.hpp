#pragma once

#include <compare>
#include <cstddef>
#include <iterator>
#include <type_traits>

namespace
{
template <bool RandomAccess>
struct CountingIterator
{
    using iterator_category = std::conditional_t<RandomAccess, std::random_access_iterator_tag, std::forward_iterator_tag>;
    using value_type = int;
    using difference_type = std::ptrdiff_t;
    using pointer = int const*;
    using reference = int const&;

    pointer current = nullptr;
    int* steps = nullptr;

    constexpr reference operator*() const
    {
        return *current;
    }

    constexpr pointer operator->() const
    {
        return current;
    }

    constexpr CountingIterator& operator++()
    {
        ++current;
        ++*steps;
        return *this;
    }

    constexpr CountingIterator operator++(int)
    {
        auto previous = *this;
        ++*this;
        return previous;
    }

    constexpr bool operator==(CountingIterator const& other) const
    {
        return current == other.current;
    }

    constexpr CountingIterator& operator--() requires RandomAccess
    {
        --current;
        ++*steps;
        return *this;
    }

    constexpr CountingIterator operator--(int) requires RandomAccess
    {
        auto previous = *this;
        --*this;
        return previous;
    }

    constexpr CountingIterator& operator+=(difference_type offset) requires RandomAccess
    {
        current += offset;
        ++*steps;
        return *this;
    }

    constexpr CountingIterator& operator-=(difference_type offset) requires RandomAccess
    {
        return *this += -offset;
    }

    constexpr reference operator[](difference_type offset) const requires RandomAccess
    {
        return *(*this + offset);
    }

    friend constexpr CountingIterator operator+(CountingIterator iterator, difference_type offset) requires RandomAccess
    {
        return iterator += offset;
    }

    friend constexpr CountingIterator operator+(difference_type offset, CountingIterator iterator) requires RandomAccess
    {
        return iterator += offset;
    }

    friend constexpr CountingIterator operator-(CountingIterator iterator, difference_type offset) requires RandomAccess
    {
        return iterator -= offset;
    }

    constexpr difference_type operator-(CountingIterator const& other) const requires RandomAccess
    {
        return current - other.current;
    }

    constexpr auto operator<=>(CountingIterator const& other) const requires RandomAccess
    {
        return current <=> other.current;
    }
};

using CountingForwardIterator = CountingIterator<false>;
using CountingRandomAccessIterator = CountingIterator<true>;

static_assert(std::forward_iterator<CountingForwardIterator>);
static_assert(std::random_access_iterator<CountingRandomAccessIterator>);
} // namespace
