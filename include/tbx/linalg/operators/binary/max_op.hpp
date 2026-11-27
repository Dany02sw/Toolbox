#pragma once

#include <algorithm>
#include <limits>

#include <tbx/concepts/arithmetic.hpp>

namespace tbx::linalg {

    struct MaxOp {
        template <concepts::Arithmetic A, concepts::Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return std::max(a, b);
        }

        template <concepts::Arithmetic T>
        [[nodiscard]] static constexpr T identity() noexcept { return std::numeric_limits<T>::lowest(); }
    };

} // namespace tbx::linalg