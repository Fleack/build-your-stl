#include <type_traits>
#include <utility>

#include <bys/array.hpp>
#include <bys/test/test.hpp>

namespace
{
using Array = bys::array<int, 3>;

template <bys::array<int, 2> Values>
struct ArrayTag
{};
} // namespace

STATIC_CHECK(std::is_same_v<ArrayTag<bys::array<int, 2>{1, 2}>, ArrayTag<bys::array<int, 2>{1, 2}>> && !std::is_same_v<ArrayTag<bys::array<int, 2>{1, 2}>, ArrayTag<bys::array<int, 2>{2, 1}>>,
    "arrays of structural elements must be usable as template arguments");

STATIC_CHECK(noexcept(bys::get<0>(std::declval<Array&>())) && noexcept(bys::get<0>(std::declval<Array const&>())) && noexcept(bys::get<0>(std::declval<Array&&>())) && noexcept(bys::get<0>(std::declval<Array const&&>())),
    "all get overloads must be noexcept");

STATIC_CHECK(bys::to_array("hi") == bys::array<char, 3>{'h', 'i', '\0'},
    "to_array must support string literals in constant expressions");

STATIC_CHECK([] {
    Array items{1, 2};
    auto const& view = items;
    STATIC_CHECK(std::is_same_v<decltype(items[0]), int&> && std::is_same_v<decltype(view[0]), int const&> && std::is_same_v<decltype(items.at(0)), int&> && std::is_same_v<decltype(view.at(0)), int const&> && std::is_same_v<decltype(items.front()), int&> && std::is_same_v<decltype(view.front()), int const&> && std::is_same_v<decltype(items.back()), int&> && std::is_same_v<decltype(view.back()), int const&>,
        "element access must preserve constness and return references");
    STATIC_CHECK(std::is_same_v<decltype(items.data()), int*> && std::is_same_v<decltype(view.data()), int const*>,
        "data must return a pointer with the matching const qualification");
    STATIC_CHECK(noexcept(items.size()) && noexcept(items.max_size()) && noexcept(items.empty()) && noexcept(items.data()) && noexcept(view.data()) && noexcept(items.begin()) && noexcept(view.begin()) && noexcept(items.end()) && noexcept(view.end()) && noexcept(items.cbegin()) && noexcept(items.cend()) && noexcept(items.rbegin()) && noexcept(view.rbegin()) && noexcept(items.rend()) && noexcept(view.rend()) && noexcept(items.crbegin()) && noexcept(items.crend()), "capacity, data and iterator access must be noexcept");

    if (items.empty() || items.size() != 3 || items.max_size() != 3 || view.back() != 0 || items.data() != &items.front() || view.data() != &view.front() || items.end() - items.begin() != 3 || view.end() - view.begin() != 3 || items.cbegin() != view.begin() || items.cend() != view.end() || *items.rbegin() != 0 || items.rend() - items.rbegin() != 3 || *view.rbegin() != 0 || view.rend() - view.rbegin() != 3 || items.crbegin() != view.rbegin() || items.crend() != view.rend())
    {
        return false;
    }

    items.at(0) = 7;
    if (view.at(0) != 7 || view[0] != 7)
    {
        return false;
    }

    Array other{};
    other.fill(9);
    items.swap(other);
    return items == Array{9, 9, 9} && other == Array{7, 2, 0};
}(),
    "array operations must work in constant expressions");

STATIC_CHECK([] {
    int const source[]{4, 5};
    auto items = bys::to_array(source);
    STATIC_CHECK(std::is_same_v<decltype(items), bys::array<int, 2>>, "to_array must remove top-level const from the element type");
    auto& [first, second] = items;
    first = 7;
    return source[0] == 4 && bys::get<0>(items) == 7 && second == 5 && bys::get<1>(std::as_const(items)) == 5;
}(),
    "to_array, get and structured bindings must work in constant expressions");
