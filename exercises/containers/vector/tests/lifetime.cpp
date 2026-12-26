#include "element.hpp"

#include <cstdint>
#include <memory>
#include <type_traits>
#include <utility>

#include <bys/test/test.hpp>
#include <bys/vector.hpp>

namespace
{
using Vector = bys::vector<int>;

struct Node
{
    int value;
    bys::vector<Node> children;
};

using vector_test::Counts;
using vector_test::Element;
} // namespace

STATIC_CHECK(std::is_nothrow_default_constructible_v<Vector>&& std::is_nothrow_move_constructible_v<Vector>&& std::is_nothrow_move_assignable_v<Vector>, "default-allocator construction and moves must be noexcept");

TEST_CASE("vector.element_lifetime")
{
    Counts counts;
    {
        bys::vector<Element> items;
        items.reserve(8);
        CHECK_EQ(counts.live, 0);
        items.emplace_back(counts, 1);
        items.emplace_back(counts, 2);
        items.emplace_back(counts, 3);
        CHECK_EQ(counts.live, 3);
        items.erase(items.cbegin() + 1);
        CHECK_EQ(counts.live, 2);
        CHECK_EQ(items.back().value, 3);
        items.pop_back();
        CHECK_EQ(counts.live, 1);
        items.clear();
        CHECK_EQ(counts.live, 0);
        items.emplace_back(counts, 4);
        CHECK_EQ(counts.live, 1);
    }
    CHECK_EQ(counts.live, 0);
}

TEST_CASE("vector.move_only_elements")
{
    bys::vector<std::unique_ptr<int>> source;
    source.push_back(std::make_unique<int>(1));
    source.insert(source.cbegin(), std::make_unique<int>(2));
    auto const original = source.front().get();
    source.reserve(source.capacity() + 4);
    CHECK(source.front().get() == original);
    auto const storage = source.data();

    auto moved = std::move(source);
    CHECK(moved.data() == storage);
    REQUIRE(moved.size() == 2 && moved.front() && moved.back());
    CHECK_EQ(*moved.front(), 2);
    CHECK_EQ(*moved.back(), 1);
    source = std::move(moved);
    CHECK(source.data() == storage);
    source.erase(source.cbegin());
    REQUIRE(source.size() == 1 && source.front());
    CHECK_EQ(*source.front(), 1);
}

TEST_CASE("vector.overaligned_elements")
{
    struct alignas(64) Aligned
    {
        int value;
    };

    bys::vector<Aligned> items;
    items.emplace_back(Aligned{7});
    items.reserve(items.capacity() + 8);
    CHECK(reinterpret_cast<std::uintptr_t>(items.data()) % alignof(Aligned) == 0);
    CHECK_EQ(items.front().value, 7);
}

TEST_CASE("vector.incomplete_element_type")
{
    Node root{1, {}};
    root.children.push_back(Node{2, {}});
    root.children.front().children.push_back(Node{3, {}});
    CHECK_EQ(root.children.front().children.front().value, 3);
}
