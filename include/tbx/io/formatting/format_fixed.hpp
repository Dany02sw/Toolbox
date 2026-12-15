#pragma once

#include <concepts>
#include <iomanip>
#include <sstream>
#include <string>

namespace tbx::io {

    /// @brief Formats `value` as a fixed-point string with exactly `precision` decimal digits.
    template <std::floating_point T>
    [[nodiscard]] std::string formatFixed(T value, int precision) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(precision) << value;
        return oss.str();
    }

} // namespace tbx::io