#include "counting_iterator.hpp"

#include <algorithm>
#include <array>
#include <deque>
#include <functional>
#include <iterator>
#include <list>
#include <numeric>

#include <bys/lower_bound.hpp>
#include <bys/test/test.hpp>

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

struct ComparisonResult
{
    bool value;

    explicit operator bool() const
    {
        return value;
    }

    bool operator!() const = delete;
};

struct Record
{
    explicit Record(int value)
        : value(value)
    {}
    Record(Record const&) = delete;

    int value;

    ComparisonResult operator<(Key const& key) const
    {
        return {value < key.value};
    }
};
} // namespace

TEST_CASE("lower_bound.small_partitions_with_comparator")
{
    constexpr int max_length = 32;
    int items[max_length]{};
    for (int length = 0; length <= max_length; ++length)
    {
        for (int boundary = 0; boundary <= length; ++boundary)
        {
            std::fill(items, items + boundary, 0);
            std::fill(items + boundary, items + length, 1);
            REQUIRE(bys::lower_bound(items, items + length, 1, std::not_equal_to<>{}) == items + boundary);
        }
    }
}

TEST_CASE("lower_bound.forward_small_partitions_with_comparator")
{
    constexpr int max_length = 32;
    int items[max_length]{};
    for (int length = 0; length <= max_length; ++length)
    {
        for (int boundary = 0; boundary <= length; ++boundary)
        {
            std::fill(items, items + boundary, 0);
            std::fill(items + boundary, items + length, 1);
            int steps = 0;
            CountingForwardIterator const first{items, &steps};
            CountingForwardIterator const last{items + length, &steps};
            CountingForwardIterator const expected{items + boundary, &steps};
            REQUIRE(bys::lower_bound(first, last, 1, std::not_equal_to<>{}) == expected);
        }
    }
}

TEST_CASE("lower_bound.partitioned_with_comparator")
{
    auto const before = [](int element, int value) { return element % 2 == value; };
    std::array parity_items{7, 3, 5, 8, 4, 2};
    auto const original_parity = parity_items;
    CHECK(bys::lower_bound(parity_items.begin(), parity_items.end(), 1, before) == parity_items.begin() + 3);
    CHECK(parity_items == original_parity);
}

TEST_CASE("lower_bound.bidirectional_and_noncontiguous_iterators_with_comparator")
{
    std::list<int> const linked{1, 3, 3, 5, 7};
    CHECK(bys::lower_bound(linked.rbegin(), linked.rend(), 3, std::greater<>{}) == std::next(linked.rbegin(), 2));

    std::deque<int> segmented(1024);
    std::iota(segmented.begin(), segmented.end(), 0);
    CHECK(bys::lower_bound(segmented.begin(), segmented.end(), 300, std::less<>{}) == segmented.begin() + 300);
}

TEST_CASE("lower_bound.heterogeneous_noncopyable_values")
{
    Record const items[]{Record{1}, Record{3}, Record{3}, Record{5}};
    Key const key{3};
    CHECK(bys::lower_bound(items, items + 4, key) == items + 1);

    int const offset = 1;
    auto const before = [offset](Record const& item, Key const& key) -> ComparisonResult {
        return {item.value < key.value + offset};
    };
    CHECK(bys::lower_bound(items, items + 4, key, before) == items + 3);
}

TEST_CASE("lower_bound.descending")
{
    int const items[]{9, 7, 7, 4, 1};
    bool (*before)(int, int) = [](int element, int value) { return element > value; };
    CHECK(bys::lower_bound(items, items + 5, 10, before) == items);
    CHECK(bys::lower_bound(items, items + 5, 7, before) == items + 1);
    CHECK(bys::lower_bound(items, items + 5, 6, before) == items + 3);
    CHECK(bys::lower_bound(items, items + 5, 0, before) == items + 5);
}

TEST_CASE("lower_bound.empty_and_throwing_comparator")
{
    struct ComparisonError
    {};
    struct Element
    {
        bool operator<(int) const
        {
            throw ComparisonError{};
        }
    };

    Element elements[1]{};
    CHECK(bys::lower_bound(elements, elements, 1) == elements);
    CHECK_THROWS_AS(bys::lower_bound(elements, elements + 1, 1), ComparisonError);

    int items[]{1};
    auto const before = [](int, int) -> bool { throw ComparisonError{}; };

    CHECK(bys::lower_bound(items, items, 1, before) == items);
    CHECK_THROWS_AS(bys::lower_bound(items, items + 1, 1, before), ComparisonError);
}

TEST_CASE("lower_bound.const_lvalue_comparator")
{
    struct Compare
    {
        bool operator()(int element, int value)
        {
            return element < value;
        }
    };

    int const items[]{1, 3, 3, 5};
    Compare const before{};
    CHECK(bys::lower_bound(items, items + 4, 3, before) == items + 1);
}

TEST_CASE("lower_bound.comparator_by_reference")
{
    struct Entry
    {
        int value;
    };

    struct Compare
    {
        Compare() = default;
        Compare(Compare const&) = delete;

        int calls = 0;

        bool operator()(Entry const& element, Key const& key)
        {
            ++calls;
            return element.value < key.value;
        }
    };

    Entry const items[]{{1}, {3}, {3}, {5}};
    Compare before;
    CHECK(bys::lower_bound(items, items + 4, Key{3}, std::ref(before)) == items + 1);
    CHECK(before.calls > 0);
}

TEST_CASE("lower_bound.pointer_order")
{
    int first = 0;
    int second = 0;
    int third = 0;
    std::array items{&first, &second, &third};
    std::sort(items.begin(), items.end(), std::less<>{});

    for (auto it = items.begin(); it != items.end(); ++it)
    {
        CHECK(bys::lower_bound(items.begin(), items.end(), *it) == it);
    }
}
