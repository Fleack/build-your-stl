#include <iterator>
#include <sstream>

#include <bys/find.hpp>
#include <bys/test/test.hpp>

namespace
{
struct Needle
{
    int value;
};

struct Element
{
    int value;

    bool operator==(Needle const& needle) const
    {
        return value == needle.value;
    }
};
} // namespace

TEST_CASE("find.const_elements")
{
    int const items[]{1, 2};
    CHECK(bys::find(items, items + 2, 2) == items + 1);
}

TEST_CASE("find.single_pass")
{
    std::istringstream input("4 8 15");
    using Iterator = std::istream_iterator<int>;
    auto const match = bys::find(Iterator{input}, Iterator{}, 8);
    REQUIRE(match != Iterator{});
    CHECK_EQ(*match, 8);
}

TEST_CASE("find.different_value_type")
{
    Element items[]{{1}, {2}, {3}};
    CHECK(bys::find(items, items + 3, Needle{2}) == items + 1);
}
