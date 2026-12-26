#include <algorithm>
#include <memory>
#include <string>
#include <utility>

#include <bys/array.hpp>
#include <bys/test/test.hpp>

namespace
{
struct AdlSwappable
{
    explicit AdlSwappable(int value)
        : value(value)
    {}
    AdlSwappable(AdlSwappable const&) = delete;
    AdlSwappable& operator=(AdlSwappable const&) = delete;

    friend void swap(AdlSwappable& left, AdlSwappable& right) noexcept
    {
        std::swap(left.value, right.value);
    }

    int value;
};

struct SwapError
{};

struct ThrowingSwap
{
    friend void swap(ThrowingSwap&, ThrowingSwap&)
    {
        throw SwapError{};
    }
};
} // namespace

TEST_CASE("array.copy_move_and_fill")
{
    bys::array<std::string, 2> source{"first", "second"};
    auto copy = source;
    copy.fill("replacement");
    CHECK_EQ(source.front(), "first");
    CHECK_EQ(source.back(), "second");
    CHECK_EQ(copy.front(), "replacement");
    CHECK_EQ(copy.back(), "replacement");
    copy = source;
    CHECK(std::ranges::equal(copy, source));

    bys::array<std::unique_ptr<int>, 1> owner{std::make_unique<int>(42)};
    auto moved = std::move(owner);
    CHECK(owner.front() == nullptr);
    owner = std::move(moved);
    CHECK(moved.front() == nullptr);
    REQUIRE(owner.front() != nullptr);
    CHECK_EQ(*owner.front(), 42);
}

TEST_CASE("array.swap_preserves_element_addresses")
{
    bys::array<AdlSwappable, 2> left{AdlSwappable{1}, AdlSwappable{2}};
    bys::array<AdlSwappable, 2> right{AdlSwappable{3}, AdlSwappable{4}};
    auto const position = left.begin();
    auto const address = std::addressof(right.back());
    STATIC_CHECK(noexcept(left.swap(right)) && noexcept(bys::swap(left, right)), "swap must honor the element exception specification");

    left.swap(right);
    CHECK(position == left.begin());
    CHECK(std::addressof(right.back()) == address);
    CHECK_EQ(position->value, 3);
    CHECK_EQ(left.back().value, 4);
    CHECK_EQ(right.front().value, 1);
    CHECK_EQ(address->value, 2);

    bys::swap(left, right);
    CHECK_EQ(position->value, 1);
    CHECK_EQ(address->value, 4);
}

TEST_CASE("array.swap_propagates_exceptions")
{
    bys::array<ThrowingSwap, 1> left{};
    bys::array<ThrowingSwap, 1> right{};
    STATIC_CHECK(!noexcept(left.swap(right)) && !noexcept(bys::swap(left, right)), "swap may throw when element swap may throw");
    CHECK_THROWS_AS(left.swap(right), SwapError);
    CHECK_THROWS_AS(bys::swap(left, right), SwapError);
}

TEST_CASE("array.zero_size_swap")
{
    bys::array<ThrowingSwap, 0> left{};
    bys::array<ThrowingSwap, 0> right{};
    STATIC_CHECK(noexcept(left.swap(right)) && noexcept(bys::swap(left, right)),
        "swapping empty arrays must be noexcept");
    left.fill(ThrowingSwap{});
    left.swap(right);
    bys::swap(left, right);
}
