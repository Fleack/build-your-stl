#include <algorithm>
#include <cstddef>
#include <deque>
#include <iterator>
#include <memory>
#include <ranges>
#include <type_traits>
#include <utility>
#include <vector>

#include <bys/span.hpp>
#include <bys/test/test.hpp>

namespace
{
using Dynamic = bys::span<int>;
using Fixed = bys::span<int, 3>;
using ReadOnly = bys::span<int const>;
using Zero = bys::span<int, 0>;

struct SourceError
{};

struct Range
{
    enum class Failure
    {
        none,
        data,
        size
    };

    int* first;
    std::size_t count;
    Failure failure;

    int* begin() const { return first; }
    int* end() const { return first + count; }
    int* data() const
    {
        if (failure == Failure::data)
        {
            throw SourceError{};
        }
        return first;
    }
    std::size_t size() const
    {
        if (failure == Failure::size)
        {
            throw SourceError{};
        }
        return count;
    }
};
} // namespace

using UnsizedRange = std::ranges::subrange<int*, std::unreachable_sentinel_t>;
STATIC_CHECK(std::is_convertible_v<std::vector<int>&, Dynamic>&& std::is_constructible_v<Fixed, std::vector<int>&> && !std::is_convertible_v<std::vector<int>&, Fixed> && std::is_constructible_v<ReadOnly, std::vector<int>> && !std::is_constructible_v<Dynamic, std::vector<int>> && !std::is_constructible_v<Dynamic, std::vector<int> const&> && !std::is_constructible_v<Dynamic, std::deque<int>&> && !std::is_constructible_v<ReadOnly, std::vector<bool>&> && !std::is_constructible_v<Dynamic, UnsizedRange> && !std::is_constructible_v<Dynamic, int*, std::unreachable_sentinel_t>,
    "range constructors must enforce contiguity, size, borrowing and element compatibility");

STATIC_CHECK(std::ranges::view<Dynamic>&& std::ranges::view<Fixed>&& std::ranges::view<Zero>&& std::ranges::borrowed_range<Dynamic>&& std::ranges::borrowed_range<Fixed>&& std::ranges::borrowed_range<Zero>&& std::ranges::contiguous_range<Fixed const>&& std::ranges::sized_range<Fixed const>&& std::ranges::common_range<Fixed const>, "span must participate in the C++20 ranges concepts");

TEST_CASE("span.range_construction")
{
    std::vector<int> items{1, 2, 3};
    auto deduced = bys::span{items};
    auto const_deduced = bys::span{std::as_const(items)};
    STATIC_CHECK(std::is_same_v<decltype(deduced), Dynamic> && std::is_same_v<decltype(const_deduced), ReadOnly>,
        "range deduction must yield dynamic extent and preserve element constness");
    Fixed const fixed{items};
    Dynamic borrowed = std::ranges::subrange(items.data() + 1, items.data() + 3);
    CHECK(deduced.data() == items.data() && const_deduced.data() == items.data());
    CHECK_EQ(deduced.size(), 3u);
    CHECK_EQ(const_deduced.size(), 3u);
    CHECK(fixed.data() == items.data());
    CHECK(borrowed.data() == items.data() + 1);
    CHECK_EQ(borrowed.size(), 2u);

    auto const read_first = [](ReadOnly view) { return view.front(); };
    CHECK_EQ(read_first(std::vector{7, 8}), 7);

    Range source{items.data(), items.size(), Range::Failure::none};
    CHECK(Dynamic{source}.data() == items.data());
    source.failure = Range::Failure::data;
    CHECK_THROWS_AS((Dynamic{source}), SourceError);
    source.failure = Range::Failure::size;
    CHECK_THROWS_AS((Dynamic{source}), SourceError);
}

TEST_CASE("span.ranges_integration")
{
    int items[]{3, 1, 2};
    std::ranges::sort(bys::span{items});
    auto found = std::ranges::find(bys::span{items}, 2);
    STATIC_CHECK(std::is_same_v<decltype(found), Fixed::iterator>, "a temporary span must return a live iterator");
    CHECK(std::to_address(found) == items + 1);
    auto reverse = bys::span{items} | std::views::reverse;
    CHECK_EQ(*reverse.begin(), 3);
}
