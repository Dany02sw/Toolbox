#pragma once

#include <cstddef>
#include <concepts>

namespace tbx::math {

    template <typename F, typename ReturnType>
    concept ProductoryCallable = requires(F f, std::size_t i) {
        { f(i) } -> std::convertible_to<ReturnType>;
    };


    template <std::size_t N, typename T, ProductoryCallable<T> F>
    [[nodiscard]] constexpr T productory(F&& f, T initial_value = T(1)) noexcept {
        T result = initial_value;
        for (std::size_t i = 0; i < N; ++i)
            result *= f(i);
        return result;
    }

} // namespace tbx::math