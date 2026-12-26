#include <array>
#include <forward_list>
#include <functional>
#include <iterator>
#include <numeric>
#include <type_traits>

#include <bys/test/test.hpp>
#include <bys/upper_bound.hpp>

namespace
{
struct MeasuredKey
{
    int value;
    int* comparisons;
};

bool operator<(MeasuredKey const& key, int element)
{
    ++*key.comparisons;
    return key.value < element;
}
} // namespace

STATIC_CHECK([] {
    int const items[]{1, 3, 3, 5};
    STATIC_CHECK(std::is_same_v<decltype(bys::upper_bound(items, items + 4, 3)), int const*>,
        "bys::upper_bound must return the iterator type");
    return bys::upper_bound(items, items + 4, 3) == items + 3;
}(),
    "bys::upper_bound must work in a constant expression");

STATIC_CHECK([] {
    int items[]{5, 3, 3, 1};
    STATIC_CHECK(std::is_same_v<decltype(bys::upper_bound(items, items + 4, 3, std::greater<>{})), int*>,
        "bys::upper_bound with a comparator must return the iterator type");
    return bys::upper_bound(items, items + 4, 3, std::greater<>{}) == items + 3;
}(),
    "bys::upper_bound with a comparator must work in a constant expression");

TEST_CASE("upper_bound.comparison_budget")
{
    constexpr int length = 4096;
    // Leave room for the constant term in the logarithmic bound.
    constexpr int budget = 32;

    std::array<int, length> items{};
    std::iota(items.begin(), items.end(), 0);
    std::forward_list<int> const forward_items(items.begin(), items.end());

    int comparisons = 0;
    auto const before = [&comparisons](int value, int element) {
        ++comparisons;
        return value < element;
    };
    for (int value : {-1, 0, length / 2, length - 2, length - 1})
    {
        int const boundary = value + 1;
        comparisons = 0;
        CHECK(bys::upper_bound(items.begin(), items.end(), MeasuredKey{value, &comparisons}) == items.begin() + boundary);
        CHECK(comparisons <= budget);

        comparisons = 0;
        auto const expected = std::next(forward_items.begin(), boundary);
        CHECK(bys::upper_bound(forward_items.begin(), forward_items.end(), value, before) == expected);
        CHECK(comparisons <= budget);
    }
}
