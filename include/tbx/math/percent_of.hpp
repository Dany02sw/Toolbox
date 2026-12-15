#pragma once

#include <concepts>

namespace tbx::math {

    /// @brief Percentage of `part` relative to `whole`; returns 0 when whole <= 0.
    template <std::floating_point T>
    [[nodiscard]] constexpr T percentOf(T part, T whole) noexcept {
        return whole > T(0) ? T(100) * part / whole : T(0);
    }

} // namespace tbx::math