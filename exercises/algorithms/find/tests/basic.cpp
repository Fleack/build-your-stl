#include <bys/find.hpp>
#include <bys/test/test.hpp>

TEST_CASE("find.empty")
{
    int items[]{1};
    CHECK(bys::find(items, items, 1) == items);
}

TEST_CASE("find.missing")
{
    int items[]{1, 3, 5};
    CHECK(bys::find(items, items + 3, 9) == items + 3);
}

TEST_CASE("find.first_match")
{
    int items[]{1, 7, 7};
    CHECK(bys::find(items, items + 3, 7) == items + 1);
}

TEST_CASE("find.respects_end")
{
    int items[]{1, 2, 3};
    CHECK(bys::find(items, items + 2, 3) == items + 2);
}
