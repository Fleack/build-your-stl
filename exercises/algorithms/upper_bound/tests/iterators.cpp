#include <forward_list>
#include <iterator>
#include <vector>

#include <bys/test/test.hpp>
#include <bys/upper_bound.hpp>

TEST_CASE("upper_bound.forward_iterators")
{
    std::forward_list<int> const items{1, 3, 3, 5, 7};
    auto const first = items.begin();
    auto const last = items.end();

    CHECK(bys::upper_bound(first, last, 0) == first);
    CHECK(bys::upper_bound(first, last, 3) == std::next(first, 3));
    CHECK(bys::upper_bound(first, last, 4) == std::next(first, 3));
    CHECK(bys::upper_bound(first, last, 7) == last);
}

TEST_CASE("upper_bound.proxy_reference")
{
    std::vector<bool> items{false, false, true, true};
    CHECK(bys::upper_bound(items.begin(), items.end(), false) == items.begin() + 2);
    CHECK(bys::upper_bound(items.begin(), items.end(), true) == items.end());
}
