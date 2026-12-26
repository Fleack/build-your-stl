#include <type_traits>

#include <bys/test/test.hpp>
#include <bys/vector.hpp>

namespace
{
using Vector = bys::vector<int>;
} // namespace

STATIC_CHECK(std::is_same_v<Vector::value_type, int>&& std::is_same_v<Vector::pointer, int*>&& std::is_same_v<Vector::const_pointer, int const*>&& std::is_same_v<Vector::reference, int&>&& std::is_same_v<Vector::const_reference, int const&>,
    "vector must expose its element types");

TEST_CASE("vector.construction")
{
    Vector empty;
    CHECK(empty.empty());
    CHECK_EQ(empty.size(), 0u);

    Vector const zeros(3);
    CHECK_EQ(zeros.size(), 3u);
    CHECK_EQ(zeros[0], 0);
    CHECK_EQ(zeros[1], 0);
    CHECK_EQ(zeros[2], 0);

    Vector const filled(3, 7);
    CHECK_EQ(filled.size(), 3u);
    CHECK_EQ(filled[0], 7);
    CHECK_EQ(filled[1], 7);
    CHECK_EQ(filled[2], 7);

    Vector const listed{3, 7};
    CHECK_EQ(listed.size(), 2u);
    CHECK_EQ(listed[0], 3);
    CHECK_EQ(listed[1], 7);
}

TEST_CASE("vector.basic_access")
{
    Vector items{1, 2, 3};
    auto const& view = items;
    CHECK_EQ(items.size(), 3u);
    CHECK_FALSE(items.empty());
    CHECK(items.capacity() >= items.size());
    CHECK_EQ(view[0], 1);
    CHECK_EQ(view.front(), 1);
    CHECK_EQ(view.back(), 3);
    items[1] = 9;
    CHECK_EQ(view[1], 9);
    CHECK_EQ(view.data()[1], 9);
}
