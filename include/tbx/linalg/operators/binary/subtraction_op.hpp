#pragma once

#include <tbx/concepts/arithmetic.hpp>

namespace tbx::linalg {

    struct SubtractionOp {
        template <concepts::Arithmetic A, concepts::Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return a - b;
        }
    };

} // namespace tbx::linalg