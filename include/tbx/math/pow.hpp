#pragma once

#include <cstddef>
#include <tbx/math/productory.hpp>


namespace tbx::math {

    template <std::ptrdiff_t N, typename T>
    [[nodiscard]] constexpr T pow(const T base) noexcept {
        if constexpr (N >= 0) 
            return productory<std::size_t(N), T>([base](std::size_t) { return base; });
        else
            return productory<std::size_t(-N), T>([inv_base = T(1)/base] (std::size_t) { return inv_base; });
    }

} // namespace tbx::math