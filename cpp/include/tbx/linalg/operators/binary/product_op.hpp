#pragma once

#include <tbx/concepts/arithmetic.hpp>

namespace tbx::linalg {

    struct ProductOp {
        template <concepts::Arithmetic A, concepts::Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return a * b;
        }

        template <concepts::Arithmetic T>
        [[nodiscard]] static constexpr T identity() noexcept { return T{1}; }
    };

} // namespace tbx::linalg