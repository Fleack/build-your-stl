#include <bys/find.hpp>
#include <bys/test/test.hpp>

namespace
{
struct CountedElement
{
    int value;
    int* comparisons;

    bool operator==(int needle) const
    {
        ++*comparisons;
        return value == needle;
    }
};
} // namespace

STATIC_CHECK([] {
    int items[]{1, 2, 3};
    return bys::find(items, items + 3, 2) == items + 1;
}(),
    "bys::find must work in a constant expression");

TEST_CASE("find.comparison_limit")
{
    int comparisons = 0;
    CountedElement items[]{{1, &comparisons}, {2, &comparisons}, {3, &comparisons}};

    CHECK(bys::find(items, items + 3, 9) == items + 3);
    CHECK(comparisons <= 3);
}
