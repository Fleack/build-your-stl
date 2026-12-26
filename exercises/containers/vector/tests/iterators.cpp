#include <algorithm>
#include <array>
#include <iterator>
#include <limits>
#include <memory>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include <bys/test/test.hpp>
#include <bys/vector.hpp>

namespace
{
using Vector = bys::vector<int>;
} // namespace

STATIC_CHECK(std::is_unsigned_v<Vector::size_type>&& std::is_signed_v<Vector::difference_type>&& std::is_same_v<Vector::iterator, std::ranges::iterator_t<Vector>>&& std::is_same_v<Vector::const_iterator, std::ranges::iterator_t<Vector const>>&& std::is_same_v<Vector::reverse_iterator, std::reverse_iterator<Vector::iterator>>&& std::is_same_v<Vector::const_reverse_iterator, std::reverse_iterator<Vector::const_iterator>>,
    "vector must expose its size and iterator types");

STATIC_CHECK(std::ranges::contiguous_range<Vector>&& std::ranges::contiguous_range<Vector const>,
    "mutable and const vectors must be contiguous ranges");

STATIC_CHECK(std::is_same_v<decltype(bys::vector{1, 2}), Vector>&& std::is_same_v<decltype(bys::vector(std::declval<int*>(), std::declval<int*>())), Vector>,
    "deduction must work for initializer lists and iterator pairs");

TEST_CASE("vector.range_construction")
{
    int const source[]{2, 4, 6, 8};
    Vector const subrange(source + 1, source + 3);
    CHECK(std::ranges::equal(subrange, std::array{4, 6}));

    std::istringstream input("5 6 7 8");
    using Iterator = std::istream_iterator<int>;
    Vector const single_pass(Iterator{input}, Iterator{});
    CHECK(std::ranges::equal(single_pass, std::array{5, 6, 7, 8}));
}

TEST_CASE("vector.assignment")
{
    Vector items{9, 8, 7};
    items.assign(2, 4);
    CHECK(std::ranges::equal(items, std::array{4, 4}));

    int const source[]{1, 2, 3, 4};
    items.assign(source + 1, source + 3);
    CHECK(std::ranges::equal(items, std::array{2, 3}));
    std::istringstream input("5 6 7");
    using Iterator = std::istream_iterator<int>;
    items.assign(Iterator{input}, Iterator{});
    CHECK(std::ranges::equal(items, std::array{5, 6, 7}));

    items.assign({8, 9});
    CHECK(std::ranges::equal(items, std::array{8, 9}));
    CHECK(&(items = {1, 2, 3}) == &items);
    CHECK(std::ranges::equal(items, std::array{1, 2, 3}));
    items.assign(source, source);
    CHECK(items.empty());
}

TEST_CASE("vector.access_and_iterators")
{
    Vector items{4, 1, 3};
    auto const& view = items;
    STATIC_CHECK(std::is_same_v<decltype(items[0]), int&> && std::is_same_v<decltype(view[0]), int const&> && std::is_same_v<decltype(items.at(0)), int&> && std::is_same_v<decltype(view.at(0)), int const&> && std::is_same_v<decltype(items.front()), int&> && std::is_same_v<decltype(view.front()), int const&> && std::is_same_v<decltype(items.back()), int&> && std::is_same_v<decltype(view.back()), int const&> && std::is_same_v<decltype(items.data()), int*> && std::is_same_v<decltype(view.data()), int const*>,
        "element access must preserve constness and return references or pointers");
    STATIC_CHECK(noexcept(view.data()) && noexcept(items.data()) && noexcept(view.size()) && noexcept(view.capacity()) && noexcept(view.empty()) && noexcept(items.begin()) && noexcept(view.begin()) && noexcept(items.end()) && noexcept(view.end()) && noexcept(items.cbegin()) && noexcept(items.cend()) && noexcept(items.rbegin()) && noexcept(view.rbegin()) && noexcept(items.rend()) && noexcept(view.rend()) && noexcept(items.crbegin()) && noexcept(items.crend()), "capacity, data and iterator queries must be noexcept");

    Vector empty;
    CHECK(empty.begin() == empty.end());
    CHECK(empty.rbegin() == empty.rend());

    std::ranges::sort(items);
    items.at(1) = 2;
    items.back() = 5;
    CHECK_EQ(view.front(), 1);
    CHECK_EQ(view[1], 2);
    CHECK_EQ(view.at(2), 5);
    CHECK(items.data() == std::to_address(items.begin()));
    CHECK(view.data() == std::to_address(view.begin()));
    CHECK(view.data() + 2 == std::addressof(view.back()));
    CHECK(items.cbegin() == view.begin());
    CHECK(items.cend() == view.end());
    CHECK_EQ(view.end() - view.begin(), 3);
    CHECK(items.crbegin() == view.rbegin());
    CHECK(items.crend() == view.rend());
    CHECK_EQ(*items.rbegin(), 5);
    CHECK_EQ(view.rend() - view.rbegin(), 3);
    CHECK_THROWS_AS(items.at(items.size()), std::out_of_range);
    CHECK_THROWS_AS(view.at(std::numeric_limits<Vector::size_type>::max()), std::out_of_range);
}
