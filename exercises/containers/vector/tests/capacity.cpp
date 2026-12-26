#include <algorithm>
#include <array>
#include <type_traits>
#include <utility>

#include <bys/test/test.hpp>
#include <bys/vector.hpp>

namespace
{
using Vector = bys::vector<int>;
} // namespace

STATIC_CHECK(noexcept(std::declval<Vector const&>().max_size()), "max_size must be noexcept");

TEST_CASE("vector.reserve_and_shrink")
{
    Vector items{1, 2, 3};
    items.reserve(items.capacity() + 32);
    auto const capacity = items.capacity();
    auto const first = items.begin();
    auto const last = items.end();
    auto const data = items.data();
    CHECK(capacity >= 35);
    CHECK(std::ranges::equal(items, std::array{1, 2, 3}));

    items.reserve(0);
    items.reserve(capacity);
    REQUIRE(items.data() == data);
    CHECK_EQ(items.capacity(), capacity);
    CHECK(items.begin() == first);
    CHECK(items.end() == last);
    items.push_back(4);
    REQUIRE(items.data() == data);
    CHECK_EQ(*first, 1);
    CHECK_EQ(items.capacity(), capacity);

    items.shrink_to_fit();
    CHECK(items.capacity() >= items.size() && items.capacity() <= capacity);
    CHECK(std::ranges::equal(items, std::array{1, 2, 3, 4}));
}

TEST_CASE("vector.resize_and_clear")
{
    Vector items{1, 2};
    items.resize(4);
    CHECK(std::ranges::equal(items, std::array{1, 2, 0, 0}));
    items.resize(6, 9);
    CHECK(std::ranges::equal(items, std::array{1, 2, 0, 0, 9, 9}));
    auto const capacity = items.capacity();
    items.resize(3);
    CHECK(std::ranges::equal(items, std::array{1, 2, 0}));
    CHECK_EQ(items.capacity(), capacity);
    items.clear();
    CHECK(items.empty());
    CHECK_EQ(items.capacity(), capacity);
    items.emplace_back(7);
    CHECK_EQ(items.back(), 7);
}
