#pragma once

#include <concepts>
#include <cstddef>
#include <span>
#include <array>
#include <cmath>

namespace tbx::analysis {

    namespace detail {
    
        template <std::floating_point T, std::size_t N>
        using RateBufferType = std::array<T, N - 1>;
    
    } // namespace detail
    

    template <std::floating_point T>
    [[nodiscard]] T logRate(T next, T previous) {
        return std::log(next / previous);
    }

    template <std::floating_point T, std::size_t N>
    [[nodiscard]] detail::RateBufferType<T, N> convergenceRate(std::span<const T, N> errors, std::span<const T, N> h) {
        detail::RateBufferType<T, N> p;
        for (std::size_t i = 0; i < N - 1; ++i)
            p[i] = logRate(errors[i + 1], errors[i]) / logRate(h[i + 1], h[i]);
        return p;
    }

    template <std::floating_point T, std::size_t N>
    [[nodiscard]] detail::RateBufferType<T, N> convergenceRate(const std::array<T, N>& errors, const std::array<T, N>& h) {
        return convergenceRate(std::span<const T, N>(errors), std::span<const T, N>(h));
    }

    template <std::floating_point T, std::size_t N>
    [[nodiscard]] detail::RateBufferType<T, N> convergenceRate(std::span<const T, N> errors, T ratio) {
        detail::RateBufferType<T, N> p;
        for (std::size_t i = 0; i < N - 1; ++i)
            p[i] = logRate(errors[i + 1], errors[i]) / std::log(ratio);
        return p;
    }

    template <std::floating_point T, std::size_t N>
    [[nodiscard]] detail::RateBufferType<T, N> convergenceRate(const std::array<T, N>& errors, T ratio) {
        return convergenceRate(std::span<const T, N>(errors), ratio);
    }
    

} // namespace tbx::analysis