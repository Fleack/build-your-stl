#include <compare>
#include <limits>
#include <string>

#include <bys/test/test.hpp>
#include <bys/vector.hpp>

namespace
{
using Vector = bys::vector<int>;
} // namespace

TEST_CASE("vector.copy_is_independent")
{
    bys::vector<std::string> const source{"first", "second"};
    auto copy = source;
    copy.front() = "changed";
    CHECK_EQ(source.front(), "first");
    CHECK_EQ(copy.back(), "second");

    bys::vector<std::string> target{"old", "values", "extra"};
    CHECK(&(target = source) == &target);
    CHECK_EQ(target.size(), source.size());
    target.back() = "different";
    CHECK_EQ(source.back(), "second");
    auto const& self = target;
    target = self;
    CHECK_EQ(target.back(), "different");
}

TEST_CASE("vector.lexicographic_comparison")
{
    Vector const left{1, 2, 9};
    Vector const right{1, 3, 0};
    CHECK(left == Vector{1, 2, 9});
    CHECK(left != right);
    CHECK(left < right && left <= right && right > left && right >= left);
    CHECK((left <=> right) == std::strong_ordering::less);
    CHECK((left <=> Vector{1, 2}) == std::strong_ordering::greater);
    CHECK((left <=> Vector{1, 2, 9}) == std::strong_ordering::equal);
    CHECK(Vector{} < left);

    bys::vector<double> const nan{std::numeric_limits<double>::quiet_NaN()};
    CHECK((nan <=> bys::vector<double>{0.0}) == std::partial_ordering::unordered);
}
