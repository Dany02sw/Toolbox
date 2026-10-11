#include <catch2/catch_test_macros.hpp>
#include <toolbox/exceptions/not_implemented.hpp>

namespace {

    void foo() {
        throw toolbox::except::NotImplemented();
    }

} // namespace

TEST_CASE("NotImplemented exception", "[not_implemented]") {
    REQUIRE_THROWS_AS(foo(), toolbox::except::NotImplemented);
}