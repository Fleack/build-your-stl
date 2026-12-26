#include "counting_iterator.hpp"

#include <algorithm>
#include <deque>
#include <forward_list>
#include <iterator>
#include <list>
#include <numeric>
#include <vector>

#include <bys/lower_bound.hpp>
#include <bys/test/test.hpp>

TEST_CASE("lower_bound.forward_iterators")
{
    std::forward_list<int> const items{1, 3, 3, 5, 7};
    auto const first = items.begin();
    auto const last = items.end();

    CHECK(bys::lower_bound(first, last, 0) == first);
    CHECK(bys::lower_bound(first, last, 3) == std::next(first));
    CHECK(bys::lower_bound(first, last, 4) == std::next(first, 3));
    CHECK(bys::lower_bound(first, last, 8) == last);
}

TEST_CASE("lower_bound.proxy_reference")
{
    std::vector<bool> items{false, false, true, true};
    CHECK(bys::lower_bound(items.begin(), items.end(), true) == items.begin() + 2);
}

TEST_CASE("lower_bound.bidirectional_and_noncontiguous_iterators")
{
    std::list<int> const linked{1, 3, 3, 5, 7};
    CHECK(bys::lower_bound(linked.begin(), linked.end(), 3) == std::next(linked.begin()));

    std::deque<int> segmented(1024);
    std::iota(segmented.begin(), segmented.end(), 0);
    CHECK(bys::lower_bound(segmented.cbegin(), segmented.cend(), 700) == segmented.cbegin() + 700);
}

TEST_CASE("lower_bound.forward_small_partitions")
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
            REQUIRE(bys::lower_bound(first, last, 1) == expected);
        }
    }
}
