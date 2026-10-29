#include <catch2/catch_test_macros.hpp>
#include <array>
#include <tbx/linalg/operators/elementwise/sum.hpp>

TEST_CASE("Elementwise sum with std::array", "[linalg]") {
    using tbx::linalg::operator+;
    std::array<int, 3> a{1, 2, 3};
    std::array<int, 3> b{4, 5, 6};

    auto result = a + b;

    REQUIRE(result[0] == 5);
    REQUIRE(result[1] == 7);
    REQUIRE(result[2] == 9);
}