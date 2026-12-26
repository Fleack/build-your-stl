#include <memory>

#include <bys/span.hpp>
#include <bys/test/test.hpp>

namespace
{
using Dynamic = bys::span<int>;
} // namespace

TEST_CASE("span.default_and_empty")
{
    Dynamic const dynamic;
    CHECK(dynamic.empty());
    CHECK(dynamic.data() == nullptr);
    CHECK_EQ(dynamic.size(), 0u);
    CHECK(dynamic.begin() == dynamic.end());
}

TEST_CASE("span.element_access")
{
    int items[]{1, 2, 3};
    Dynamic const view{items, 3};
    CHECK(view.data() == items);
    CHECK_EQ(view.size(), 3u);
    CHECK_EQ(view.size_bytes(), sizeof(items));
    CHECK_FALSE(view.empty());
    CHECK_EQ(view.front(), 1);
    CHECK_EQ(view.back(), 3);
    CHECK_EQ(view[1], 2);
    view[1] = 9;
    CHECK_EQ(items[1], 9);
    CHECK(view.end() - view.begin() == 3);
}

TEST_CASE("span.copy_and_rebind")
{
    auto owner = std::make_unique<int>(7);
    int* const address = owner.get();
    int other[]{1, 2};
    Dynamic view{address, 1};
    {
        Dynamic const copy = view;
        CHECK(copy.data() == address);
        copy.front() = 9;
        view = Dynamic{other};
        CHECK(copy.data() == address);
        CHECK_EQ(copy.size(), 1u);
    }
    CHECK_EQ(*owner, 9);
    CHECK(view.data() == other);
    CHECK_EQ(view.size(), 2u);
}
