#include <cstddef>
#include <limits>
#include <stdexcept>
#include <type_traits>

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

STATIC_CHECK(std::is_aggregate_v<Array>, "array must be an aggregate");

STATIC_CHECK(std::is_same_v<Array::value_type, int>&& std::is_same_v<Array::size_type, std::size_t>&& std::is_same_v<Array::difference_type, std::ptrdiff_t>, "array must expose the standard value and size types");

STATIC_CHECK(std::is_same_v<Array::reference, int&>&& std::is_same_v<Array::const_reference, int const&>&& std::is_same_v<Array::pointer, int*>&& std::is_same_v<Array::const_pointer, int const*>,
    "array must expose the standard reference and pointer types");

TEST_CASE("array.aggregate_initialization")
{
    Array const value_initialized{};
    Array const partial{8};
    bys::array<NoDefault, 2> const explicit_elements{NoDefault{3}, NoDefault{5}};
    bys::array<int const, 1> const immutable{7};

    CHECK_EQ(value_initialized[0], 0);
    CHECK_EQ(value_initialized[1], 0);
    CHECK_EQ(value_initialized[2], 0);
    CHECK_EQ(partial[0], 8);
    CHECK_EQ(partial[1], 0);
    CHECK_EQ(partial[2], 0);
    CHECK_EQ(explicit_elements.front().value, 3);
    CHECK_EQ(explicit_elements.back().value, 5);
    CHECK_EQ(immutable.front(), 7);
}

TEST_CASE("array.element_access")
{
    Array items{1, 2, 3};
    items.front() = 7;
    items.back() = 9;
    items.data()[1] = 8;
    auto const& view = items;

    CHECK_EQ(view.front(), 7);
    CHECK_EQ(view[1], 8);
    CHECK_EQ(view.at(2), 9);
    CHECK(&view.back() == view.data() + 2);
    CHECK_THROWS_AS(items.at(items.size()), std::out_of_range);
    CHECK_THROWS_AS(view.at(std::numeric_limits<Array::size_type>::max()), std::out_of_range);
}
