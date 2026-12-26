#include <algorithm>
#include <functional>
#include <iterator>
#include <list>

#include <bys/test/test.hpp>
#include <bys/upper_bound.hpp>

namespace
{
struct Key
{
    explicit Key(int value)
        : value(value)
    {}
    Key(Key const&) = delete;

    int value;
};

struct Record
{
    int value;

    friend bool operator<(Key const& key, Record const& record)
    {
        return key.value < record.value;
    }
};
} // namespace

TEST_CASE("upper_bound.small_partitions_with_comparator")
{
    constexpr int max_length = 32;
    int items[max_length]{};
    for (int length = 0; length <= max_length; ++length)
    {
        for (int boundary = 0; boundary <= length; ++boundary)
        {
            std::fill(items, items + boundary, 0);
            std::fill(items + boundary, items + length, 1);
            REQUIRE(bys::upper_bound(items, items + length, 0, std::not_equal_to<>{}) == items + boundary);
        }
    }
}

TEST_CASE("upper_bound.heterogeneous_noncopyable_key")
{
    Record const items[]{{1}, {3}, {3}, {5}};
    Key const key{3};
    CHECK(bys::upper_bound(items, items + 4, key) == items + 3);

    int offset = 1;
    auto const before = [offset](Key const& key, Record const& item) {
        return key.value - offset < item.value;
    };
    CHECK(bys::upper_bound(items, items + 4, key, before) == items + 1);
}

TEST_CASE("upper_bound.descending")
{
    std::list<int> const items{9, 7, 7, 4, 1};
    auto const first = items.begin();
    auto const last = items.end();
    bool (*before)(int, int) = [](int value, int element) { return value > element; };

    CHECK(bys::upper_bound(first, last, 10, before) == first);
    CHECK(bys::upper_bound(first, last, 7, before) == std::next(first, 3));
    CHECK(bys::upper_bound(first, last, 6, before) == std::next(first, 3));
    CHECK(bys::upper_bound(first, last, 1, before) == last);
    CHECK(bys::upper_bound(first, last, 0, before) == last);
}

TEST_CASE("upper_bound.empty_and_throwing_comparator")
{
    struct ComparisonError
    {};
    int items[]{1};
    auto const before = [](int, int) -> bool { throw ComparisonError{}; };

    CHECK(bys::upper_bound(items, items, 1, before) == items);
    CHECK_THROWS_AS(bys::upper_bound(items, items + 1, 1, before), ComparisonError);
}
