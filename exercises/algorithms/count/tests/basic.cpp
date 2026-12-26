#include <bys/count.hpp>
#include <bys/test/test.hpp>

TEST_CASE("count.empty_range")
{
    int items[]{7};
    CHECK_EQ(bys::count(items, items, 7), 0);
}

TEST_CASE("count.missing")
{
    int items[]{1, 3, 5};
    CHECK_EQ(bys::count(items, items + 3, 7), 0);
}

TEST_CASE("count.all_match")
{
    int items[]{7, 7, 7};
    CHECK_EQ(bys::count(items, items + 3, 7), 3);
}

TEST_CASE("count.respects_bounds")
{
    int items[]{7, 1, 7, 7, 2, 7};
    CHECK_EQ(bys::count(items + 1, items + 5, 7), 2);
}
