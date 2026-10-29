#pragma once

#include <concepts>

namespace tbx::linalg {

    struct ModOp {
        template <std::integral A, std::integral B> 
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return a % b;
        }
    };

} // namespace tbx::linalg