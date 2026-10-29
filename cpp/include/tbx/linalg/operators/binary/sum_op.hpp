#pragma once

#include <tbx/concepts/arithmetic.hpp>

namespace tbx::linalg {

    struct SumOp {
        template <concepts::Arithmetic A, concepts::Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return a + b;
        }

        template <concepts::Arithmetic T>
        [[nodiscard]] static constexpr T identity() noexcept { return T{0}; }
    };

} // namespace tbx::linalg