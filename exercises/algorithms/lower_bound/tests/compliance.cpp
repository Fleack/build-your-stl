#include "counting_iterator.hpp"

#include <array>
#include <bit>
#include <functional>
#include <numeric>
#include <type_traits>

#include <bys/lower_bound.hpp>
#include <bys/test/test.hpp>

namespace
{
struct MeasuredKey
{
    int value;
    int* comparisons;
};

bool operator<(int element, MeasuredKey const& key)
{
    ++*key.comparisons;
    return element < key.value;
}
} // namespace

STATIC_CHECK([] {
    int const items[]{1, 3, 3, 5};
    STATIC_CHECK(std::is_same_v<decltype(bys::lower_bound(items, items + 4, 3)), int const*>,
        "bys::lower_bound must return the iterator type");
    return bys::lower_bound(items, items + 4, 3) == items + 1;
}(),
    "bys::lower_bound must work in a constant expression");

STATIC_CHECK([] {
    int items[]{5, 3, 3, 1};
    STATIC_CHECK(std::is_same_v<decltype(bys::lower_bound(items, items + 4, 3, std::greater<>{})), int*>,
        "bys::lower_bound with a comparator must return the iterator type");
    return bys::lower_bound(items, items + 4, 3, std::greater<>{}) == items + 1;
}(),
    "bys::lower_bound with a comparator must work in a constant expression");

STATIC_CHECK([] {
    int const items[]{1, 3, 3, 5};
    int steps = 0;
    CountingForwardIterator const first{items, &steps};
    CountingForwardIterator const last{items + 4, &steps};
    CountingForwardIterator const expected{items + 1, &steps};
    return bys::lower_bound(first, last, 3) == expected && bys::lower_bound(first, last, 3, std::less<>{}) == expected;
}(),
    "both bys::lower_bound overloads must support constexpr forward iterators");

TEST_CASE("lower_bound.search_complexity")
{
    std::array<int, 4096> items{};
    std::iota(items.begin(), items.end(), 0);

    int comparisons = 0;
    auto const before = [&comparisons](int element, int value) {
        ++comparisons;
        return element < value;
    };
    for (int length : {63, 256, 4093, 4096})
    {
        // These regression budgets sample the growth rates, with room for different implementations.
        int const logarithmic_size = std::bit_width(static_cast<unsigned>(length));
        int const comparison_budget = logarithmic_size + 4;
        auto const first = items.data();
        auto const last = first + length;
        int steps = 0;

        auto const check_cost = [&]<class Iterator>(int value, int step_budget) {
            Iterator const begin{first, &steps};
            Iterator const end{last, &steps};
            Iterator const expected{first + value, &steps};

            steps = 0;
            comparisons = 0;
            CHECK(bys::lower_bound(begin, end, MeasuredKey{value, &comparisons}) == expected);
            CHECK(comparisons <= comparison_budget);
            CHECK(steps <= step_budget);

            steps = 0;
            comparisons = 0;
            CHECK(bys::lower_bound(begin, end, value, before) == expected);
            CHECK(comparisons <= comparison_budget);
            CHECK(steps <= step_budget);
        };

        for (int value : {0, 1, length / 2, length - 1, length})
        {
            check_cost.operator()<CountingForwardIterator>(value, 4 * length);
            check_cost.operator()<CountingRandomAccessIterator>(value, 8 * logarithmic_size);
        }
    }
}
