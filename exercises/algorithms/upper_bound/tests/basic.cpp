#include <algorithm>

#include <bys/test/test.hpp>
#include <bys/upper_bound.hpp>

TEST_CASE("upper_bound.small_partitions")
{
    constexpr int max_length = 32;
    int items[max_length]{};
    for (int length = 0; length <= max_length; ++length)
    {
        for (int boundary = 0; boundary <= length; ++boundary)
        {
            std::fill(items, items + boundary, 0);
            std::fill(items + boundary, items + length, 1);
            REQUIRE(bys::upper_bound(items, items + length, 0) == items + boundary);
        }
    }
}

TEST_CASE("upper_bound.subrange_and_missing_values")
{
    int items[]{99, 1, 3, 3, 5, -1};
    auto const first = items + 1;
    auto const last = items + 5;

    CHECK(bys::upper_bound(first, last, 0) == first);
    CHECK(bys::upper_bound(first, last, 1) == items + 2);
    CHECK(bys::upper_bound(first, last, 3) == items + 4);
    CHECK(bys::upper_bound(first, last, 4) == items + 4);
    CHECK(bys::upper_bound(first, last, 5) == last);
    CHECK(bys::upper_bound(first, last, 6) == last);
}

TEST_CASE("upper_bound.partitioned_without_sorting")
{
    int items[]{4, 1, 4, 8, 5, 7};
    CHECK(bys::upper_bound(items, items + 6, 4) == items + 3);
}
