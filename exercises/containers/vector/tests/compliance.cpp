#include "element.hpp"

#include <bys/test/test.hpp>
#include <bys/vector.hpp>

namespace
{
using Vector = bys::vector<int>;

using vector_test::Counts;
using vector_test::Element;
} // namespace

STATIC_CHECK([] {
    Vector items{1, 3};
    items.reserve(4);
    items.emplace(items.cbegin() + 1, 2);
    items.push_back(4);
    items.pop_back();
    Vector copy = items;
    copy.resize(4, 5);
    return copy.size() == 4 && copy.capacity() >= copy.size() && copy.at(1) == 2 && copy.data()[2] == 3 && *copy.crbegin() == 5 && items.back() == 3;
}(),
    "construction, allocation, modifiers and access must work in constant expressions");

TEST_CASE("vector.amortized_growth")
{
    constexpr int count = 1024;
    Counts counts;
    {
        bys::vector<Element> items;
        for (int value = 0; value < count; ++value)
        {
            items.emplace_back(counts, value);
        }
        CHECK_EQ(items.size(), static_cast<bys::vector<Element>::size_type>(count));
        CHECK_EQ(counts.live, count);
        // Allow different growth factors while catching reallocation on every append.
        CHECK(counts.transfers < 16 * count);
        int expected = 0;
        for (auto const& element : items)
        {
            REQUIRE(element.value == expected);
            ++expected;
        }
    }
    CHECK_EQ(counts.live, 0);
}
