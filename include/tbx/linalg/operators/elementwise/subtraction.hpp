#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <tbx/linalg/operators/binary/subtraction_op.hpp>
#include <tbx/linalg/operators/elementwise/detail/elementwise_core.hpp>

namespace tbx::linalg {

    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator-(std::span<const A, N> a, std::span<const B, N> b) noexcept {
        return detail::elementwiseCore<SubtractionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator-(const std::array<A, N>& a, const std::array<B, N>& b) noexcept {
        return detail::elementwiseCore<SubtractionOp>(a, b);
    }

    

    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator-(std::span<const A, N> a, B b) noexcept {
        return detail::elementwiseCore<SubtractionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator-(const std::array<A, N>& a, B b) noexcept {
        return detail::elementwiseCore<SubtractionOp>(a, b);
    }


    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator-(A a, std::span<const B, N> b) noexcept {
        return detail::elementwiseCore<SubtractionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator-(A a, const std::array<B, N>& b) noexcept {
        return detail::elementwiseCore<SubtractionOp>(a, b);
    }


    template <typename A, std::size_t N>
    [[nodiscard]] constexpr auto operator-(std::span<const A, N> a) noexcept {
        return detail::elementwiseCore<SubtractionOp>(A(0), a);
    }
    template <typename A, std::size_t N>
    [[nodiscard]] constexpr auto operator-(const std::array<A, N>& a) noexcept {
        return detail::elementwiseCore<SubtractionOp>(A(0), a);
    }
    
} // namespace tbx::linalg