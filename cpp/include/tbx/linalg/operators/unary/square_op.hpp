#pragma once

#include <tbx/concepts/arithmetic.hpp>

namespace tbx::linalg {

    struct SquareOp {
        template <concepts::Arithmetic T>
        [[nodiscard]] static constexpr T apply(T a) noexcept { return a * a; }
    };

} // namespace tbx::linalg