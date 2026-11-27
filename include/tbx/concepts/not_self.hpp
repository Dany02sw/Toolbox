#pragma once

#include <concepts>
#include <type_traits>

namespace tbx::concepts {

    template <typename Self, typename... Args>
    concept NotSelf = (!std::same_as<std::remove_cvref_t<Args>, Self> && ...);

} // namespace tbx::concepts