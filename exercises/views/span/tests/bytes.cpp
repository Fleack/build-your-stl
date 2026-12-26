#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

#include <bys/span.hpp>
#include <bys/test/test.hpp>

namespace
{
using Fixed = bys::span<int, 4>;
using Dynamic = bys::span<int>;
using ReadOnly = bys::span<int const, 4>;

template <class S>
concept HasWritableBytes = requires (S view) { bys::as_writable_bytes(view); };
} // namespace

STATIC_CHECK(HasWritableBytes<Dynamic>&& HasWritableBytes<Fixed> && !HasWritableBytes<ReadOnly> && !HasWritableBytes<bys::span<int const>>,
    "writable bytes must require mutable elements");
STATIC_CHECK(std::is_same_v<decltype(bys::as_bytes(std::declval<ReadOnly>())), bys::span<std::byte const, 4 * sizeof(int)>>&& std::is_same_v<decltype(bys::as_bytes(std::declval<Dynamic>())), bys::span<std::byte const>>&& std::is_same_v<decltype(bys::as_writable_bytes(std::declval<Fixed>())), bys::span<std::byte, 4 * sizeof(int)>>&& std::is_same_v<decltype(bys::as_writable_bytes(std::declval<Dynamic>())), bys::span<std::byte>>,
    "byte views must preserve dynamic extent or scale a fixed extent by element size");
STATIC_CHECK(noexcept(bys::as_bytes(std::declval<ReadOnly>())) && noexcept(bys::as_writable_bytes(std::declval<Fixed>())), "byte views must be noexcept");

TEST_CASE("span.readable_bytes")
{
    std::uint32_t const items[]{0x01020304u, 0x10203040u};
    auto fixed = bys::as_bytes(bys::span{items});
    auto dynamic = bys::as_bytes(bys::span<std::uint32_t const>{items});
    CHECK(static_cast<void const*>(fixed.data()) == static_cast<void const*>(items));
    CHECK(dynamic.data() == fixed.data());
    CHECK_EQ(fixed.size(), sizeof(items));
    CHECK_EQ(dynamic.size(), sizeof(items));
    CHECK_EQ(std::memcmp(fixed.data(), items, sizeof(items)), 0);
}

TEST_CASE("span.writable_bytes")
{
    unsigned char items[]{1, 2, 3};
    auto writable = bys::as_writable_bytes(bys::span{items}.subspan(1));
    auto readable = bys::as_bytes(bys::span{items});
    REQUIRE(writable.size() == 2 && readable.size() == 3);
    writable[0] = std::byte{7};
    CHECK_EQ(items[1], 7);
    CHECK(readable[1] == std::byte{7});
    CHECK_EQ(items[0], 1);
    CHECK_EQ(items[2], 3);
}

TEST_CASE("span.empty_byte_views")
{
    auto read = bys::as_bytes(bys::span<int const>{});
    auto write = bys::as_writable_bytes(bys::span<int, 0>{});
    STATIC_CHECK(std::is_same_v<decltype(write), bys::span<std::byte, 0>>, "zero fixed extent must stay zero");
    CHECK(read.empty() && write.empty());
    CHECK(read.data() == nullptr && write.data() == nullptr);
}
