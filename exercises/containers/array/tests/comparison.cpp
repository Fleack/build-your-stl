#include <compare>
#include <limits>
#include <string>

#include <bys/array.hpp>
#include <bys/test/test.hpp>

namespace
{
using Array = bys::array<int, 3>;

struct LessOnly
{
    int value;

    friend bool operator<(LessOnly left, LessOnly right)
    {
        return left.value < right.value;
    }
};
} // namespace

TEST_CASE("array.lexicographical_comparison")
{
    Array const left{1, 2, 9};
    Array const right{1, 3, 0};
    CHECK(left != right);
    CHECK(left < right);
    CHECK(left <= right);
    CHECK(right > left);
    CHECK(right >= left);
    CHECK((left <=> right) == std::strong_ordering::less);
    CHECK((right <=> left) == std::strong_ordering::greater);
    CHECK((left <=> Array{1, 2, 9}) == std::strong_ordering::equal);

    bys::array<int, 0> const empty{};
    CHECK(empty == bys::array<int, 0>{});
    CHECK((empty <=> bys::array<int, 0>{}) == std::strong_ordering::equal);

    bys::array<LessOnly, 1> const less_only{LessOnly{1}};
    CHECK((less_only <=> bys::array<LessOnly, 1>{LessOnly{2}}) == std::weak_ordering::less);
    bys::array<double, 1> const nan{std::numeric_limits<double>::quiet_NaN()};
    CHECK((nan <=> bys::array<double, 1>{0.0}) == std::partial_ordering::unordered);
}

TEST_CASE("array.equality")
{
    Array const value_initialized{};
    Array const partial{8};
    CHECK(value_initialized == Array{0, 0, 0});
    CHECK(partial == Array{8, 0, 0});
    CHECK(Array{1, 2, 3} == Array{1, 2, 3});

    bys::array<std::string, 2> const source{"first", "second"};
    auto copy = source;
    copy.fill("replacement");
    copy = source;
    CHECK(copy == source);
}
