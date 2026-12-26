#include <bys/equal.hpp>
#include <bys/test/test.hpp>

TEST_CASE("equal.empty")
{
    int items[]{1};
    CHECK(bys::equal(items, items, items, items));
    CHECK_FALSE(bys::equal(items, items, items, items + 1));
    CHECK_FALSE(bys::equal(items, items + 1, items, items));
}

TEST_CASE("equal.respects_bounds")
{
    int const left[]{0, 1, 2, 3, 4};
    int const right[]{9, 1, 2, 3, 8};
    CHECK(bys::equal(left + 1, left + 4, right + 1, right + 4));
}

TEST_CASE("equal.different_elements")
{
    int const left[]{1, 2, 3};
    int const right[]{1, 3, 2};
    CHECK_FALSE(bys::equal(left, left + 3, right, right + 3));
}
