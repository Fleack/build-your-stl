#include <bys/count.hpp>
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
    int items[]{1, 2, 1};
    return bys::count(items, items + 3, 1) == 2;
}(),
    "bys::count must work in a constant expression");

TEST_CASE("count.empty")
{
    int comparisons = 0;
    CountedElement items[]{{7, &comparisons}};

    CHECK_EQ(bys::count(items, items, 7), 0);
    CHECK_EQ(comparisons, 0);
}

TEST_CASE("count.comparison_count")
{
    int comparisons = 0;
    CountedElement items[]{{7, &comparisons}, {1, &comparisons}, {7, &comparisons}};

    CHECK_EQ(bys::count(items, items + 3, 7), 2);
    CHECK_EQ(comparisons, 3);
}
