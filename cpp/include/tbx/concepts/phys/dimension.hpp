#pragma once

#include <cstddef>

namespace tbx::concepts::phys {

    template <std::size_t D>
    concept Dimension = (1 <= D) && (D <= 3);

} // namespace tbx::concepts::phys