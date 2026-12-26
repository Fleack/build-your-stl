#include <iterator>
#include <sstream>
#include <type_traits>

#include <bys/count.hpp>
#include <bys/test/test.hpp>

namespace
{
using StreamIterator = std::istream_iterator<int, char, std::char_traits<char>, short>;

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

STATIC_CHECK(std::is_same_v<decltype(bys::count(StreamIterator{}, StreamIterator{}, 0)), short>,
    "bys::count must return the iterator's difference_type");

TEST_CASE("count.const_elements")
{
    int const items[]{1, 2};
    CHECK_EQ(bys::count(items, items + 2, 2), 1);
}

TEST_CASE("count.single_pass")
{
    std::istringstream input("4 8 15 8");
    CHECK_EQ(bys::count(StreamIterator{input}, StreamIterator{}, 8), 2);
}

TEST_CASE("count.different_value_type")
{
    Element items[]{{2}, {1}, {2}};
    CHECK_EQ(bys::count(items, items + 3, Needle{2}), 2);
}
