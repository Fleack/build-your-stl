#include <algorithm>
#include <iterator>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include <bys/array.hpp>
#include <bys/test/test.hpp>

namespace
{
using Array = bys::array<int, 3>;

struct NoDefault
{
    explicit NoDefault(int value)
        : value(value)
    {}
    int value;
};
} // namespace

STATIC_CHECK(std::ranges::contiguous_range<Array>&& std::ranges::contiguous_range<Array const>,
    "mutable and const arrays must be contiguous ranges");

STATIC_CHECK(std::is_same_v<Array::iterator, std::ranges::iterator_t<Array>>&& std::is_same_v<Array::const_iterator, std::ranges::iterator_t<Array const>>, "begin must return the declared iterator types");

STATIC_CHECK(std::is_same_v<Array::reverse_iterator, std::reverse_iterator<Array::iterator>>&& std::is_same_v<Array::const_reverse_iterator, std::reverse_iterator<Array::const_iterator>>,
    "array must expose the standard reverse iterator types");

TEST_CASE("array.iterators_and_algorithms")
{
    Array items{3, 1, 2};
    std::ranges::sort(items);
    CHECK_EQ(items[0], 1);
    CHECK_EQ(items[1], 2);
    CHECK_EQ(items[2], 3);

    auto const& view = items;
    CHECK(std::to_address(items.begin()) == items.data());
    CHECK(std::to_address(view.begin()) == view.data());

    auto reverse = items.rbegin();
    CHECK_EQ(*reverse, 3);
    *reverse = 4;
    CHECK_EQ(*++reverse, 2);
    CHECK_EQ(*++reverse, 1);
    CHECK(++reverse == items.rend());
    CHECK_EQ(*items.crbegin(), 4);
    CHECK_EQ(std::as_const(items).crend() - std::as_const(items).crbegin(), 3);
}

TEST_CASE("array.zero_size")
{
    bys::array<NoDefault, 0> items{};
    auto const& view = items;
    CHECK(items.empty());
    CHECK_EQ(view.size(), 0u);
    CHECK_EQ(view.max_size(), 0u);
    CHECK(items.begin() == items.end());
    CHECK(view.begin() == view.end());
    CHECK(view.cbegin() == view.cend());
    CHECK(items.rbegin() == items.rend());
    CHECK(view.rbegin() == view.rend());
    CHECK(view.crbegin() == view.crend());
    CHECK_THROWS_AS(items.at(0), std::out_of_range);
    CHECK_THROWS_AS(view.at(0), std::out_of_range);
}
