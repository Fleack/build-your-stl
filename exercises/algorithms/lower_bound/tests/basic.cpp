#include <algorithm>
#include <array>

#include <bys/lower_bound.hpp>
#include <bys/test/test.hpp>

TEST_CASE("lower_bound.small_partitions")
{
    constexpr int max_length = 32;
    int items[max_length]{};
    for (int length = 0; length <= max_length; ++length)
    {
        for (int boundary = 0; boundary <= length; ++boundary)
        {
            std::fill(items, items + boundary, 0);
            std::fill(items + boundary, items + length, 1);
            REQUIRE(bys::lower_bound(items, items + length, 1) == items + boundary);
        }
    }
}

TEST_CASE("lower_bound.subrange_and_missing_values")
{
    int items[]{99, 1, 3, 3, 5, -1};
    auto const first = items + 1;
    auto const last = items + 5;

    CHECK(bys::lower_bound(first, last, 0) == first);
    CHECK(bys::lower_bound(first, last, 3) == items + 2);
    CHECK(bys::lower_bound(first, last, 4) == items + 4);
    CHECK(bys::lower_bound(first, last, 5) == items + 4);
    CHECK(bys::lower_bound(first, last, 6) == last);
}

TEST_CASE("lower_bound.partitioned_without_sorting")
{
    std::array items{4, 1, 3, 8, 5, 7};
    auto const original = items;
    CHECK(bys::lower_bound(items.begin(), items.end(), 5) == items.begin() + 3);
    CHECK(items == original);
}
