#pragma once

#include <functional>
#include <string_view>

namespace tbx::utils {

    /// @details Transparent hash so unordered_map<string, ...> lookups
    /// can take a string_view without building a temporary std::string.
    struct TransparentStringHash {
        using is_transparent = void;
        [[nodiscard]] std::size_t operator()(std::string_view sv) const noexcept {
            return std::hash<std::string_view>{}(sv);
        }
    };

} // namespace tbx::utils