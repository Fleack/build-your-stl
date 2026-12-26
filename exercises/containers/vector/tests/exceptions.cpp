#include "element.hpp"
#include "tracking_allocator.hpp"

#include <algorithm>
#include <array>
#include <limits>
#include <new>
#include <stdexcept>

#include <bys/test/test.hpp>
#include <bys/vector.hpp>

namespace
{
using Vector = bys::vector<int>;

using vector_test::Counts;
using vector_test::Element;
using vector_test::ElementError;
using vector_test::AllocationState;
using vector_test::TrackingAllocator;
} // namespace

TEST_CASE("vector.reserve_past_max_size")
{
    Vector items{1, 2, 3};
    REQUIRE(items.max_size() < std::numeric_limits<Vector::size_type>::max());
    auto const capacity = items.capacity();
    auto const data = items.data();
    CHECK_THROWS_AS(items.reserve(items.max_size() + 1), std::length_error);
    CHECK_EQ(items.capacity(), capacity);
    CHECK(items.data() == data);
    CHECK(std::ranges::equal(items, std::array{1, 2, 3}));
}

TEST_CASE("vector.constructor_rolls_back")
{
    Counts counts;
    Element const seed(counts, 7);
    counts.transfers_before_throw = 1;
    CHECK_THROWS_AS((bys::vector<Element>(3, seed)), ElementError);
    CHECK_EQ(counts.live, 1);
    CHECK_EQ(seed.value, 7);
}

TEST_CASE("vector.reserve_rolls_back")
{
    Counts counts;
    bys::vector<Element> items;
    items.reserve(2);
    items.emplace_back(counts, 1);
    items.emplace_back(counts, 2);
    auto const data = items.data();
    auto const capacity = items.capacity();

    counts.transfers_before_throw = 1;
    CHECK_THROWS_AS(items.reserve(capacity + 1), ElementError);
    REQUIRE(items.size() == 2);
    CHECK_EQ(items.capacity(), capacity);
    CHECK(items.data() == data);
    CHECK_EQ(items.front().value, 1);
    CHECK_EQ(items.back().value, 2);
    CHECK_EQ(counts.live, 2);
}

TEST_CASE("vector.append_rolls_back_on_growth")
{
    Counts counts;
    Element const seed(counts, 7);
    bys::vector<Element> items;
    items.reserve(2);
    while (items.size() < items.capacity())
    {
        items.emplace_back(counts, 3);
    }
    auto const data = items.data();
    auto const size = items.size();
    auto const capacity = items.capacity();
    int const live_before = counts.live;

    counts.transfers_before_throw = 1;
    CHECK_THROWS_AS(items.push_back(seed), ElementError);
    REQUIRE(items.size() == size);
    CHECK_EQ(items.capacity(), capacity);
    CHECK(items.data() == data);
    CHECK_EQ(items.front().value, 3);
    CHECK_EQ(items.back().value, 3);
    CHECK_EQ(counts.live, live_before);
}

TEST_CASE("vector.allocator_failure")
{
    AllocationState state;
    using Alloc = TrackingAllocator<int>;
    bys::vector<int, Alloc> items({1, 2, 3}, Alloc(state));
    auto const data = items.data();
    auto const capacity = items.capacity();
    auto const slots = state.live_slots;

    state.fail_allocation = true;
    CHECK_THROWS_AS(items.reserve(capacity + 1), std::bad_alloc);
    CHECK(items.data() == data);
    CHECK_EQ(items.capacity(), capacity);
    CHECK(std::ranges::equal(items, std::array{1, 2, 3}));
    CHECK_EQ(state.live_slots, slots);
    CHECK_EQ(state.live_elements, 3);
}
