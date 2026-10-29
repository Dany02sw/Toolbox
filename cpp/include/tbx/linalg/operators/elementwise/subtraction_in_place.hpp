#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <tbx/linalg/operators/binary/subtraction_op.hpp>
#include <tbx/linalg/operators/elementwise/detail/elementwise_in_place_core.hpp>

namespace tbx::linalg {

    template <typename A, typename B, std::size_t N>
    constexpr void operator-=(std::span<A, N> a, std::span<const B, N> b) noexcept {
        return detail::elementwiseInPlaceCore<SubtractionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
    constexpr void operator-=(std::array<A, N>& a, const std::array<B, N>& b) noexcept {
        return detail::elementwiseInPlaceCore<SubtractionOp>(a, b);
    }

    
    
    template <typename A, typename B, std::size_t N>
    constexpr void operator-=(std::span<A, N> a, B b) noexcept {
        return detail::elementwiseInPlaceCore<SubtractionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
    constexpr void operator-=(std::array<A, N>& a, B b) noexcept {
        return detail::elementwiseInPlaceCore<SubtractionOp>(a, b);
    }

} // namespace tbx::linalg