#pragma once

#include <tbx/concepts/arithmetic.hpp>

namespace tbx::linalg {

    struct IdentityOp {
        template <concepts::Arithmetic T>
        [[nodiscard]] static constexpr T apply(T a) noexcept { return a; }
    };

} // namespace tbx::linalg