#pragma once

#include <cmath>

#include <tbx/concepts/arithmetic.hpp>

namespace tbx::linalg {

    struct AbsOp {
        template <concepts::Arithmetic T>
        [[nodiscard]] static constexpr T apply(T a) noexcept { return std::abs(a); }
    };

} // namespace tbx::linalg