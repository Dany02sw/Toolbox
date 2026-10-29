#include <catch2/catch_test_macros.hpp>
#include <tbx/except/not_implemented.hpp>

namespace {

    void foo() {
        throw tbx::except::NotImplemented();
    }

} // namespace

TEST_CASE("NotImplemented exception", "[not_implemented]") {
    REQUIRE_THROWS_AS(foo(), tbx::except::NotImplemented);
}