#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <tbx/linalg/operators/detail/concepts.hpp>

namespace tbx::linalg::detail {


    template<typename Op, typename A, typename B, std::size_t N>
        requires BinaryOperator<Op, A, B>
    constexpr void elementwiseInPlaceCore(std::span<A, N> a, std::span<const B, N> b) noexcept {
        for (std::size_t i = 0; i < N; ++i)
            a[i] = static_cast<A>(Op::apply(a[i], b[i]));
    }
    template<typename Op, typename A, typename B, std::size_t N>
    constexpr void elementwiseInPlaceCore(std::array<A, N>& a, const std::array<B, N>& b) noexcept {
        return elementwiseInPlaceCore<Op>(std::span<A, N>(a), std::span<const B, N>(b));
    }



    template<typename Op, typename A, typename B, std::size_t N>
        requires BinaryOperator<Op, A, B>
    constexpr void elementwiseInPlaceCore(std::span<A, N> a, B b) noexcept {
        for (std::size_t i = 0; i < N; ++i)
            a[i] = static_cast<A>(Op::apply(a[i], b));
    }
    template<typename Op, typename A, typename B, std::size_t N>
    constexpr void elementwiseInPlaceCore(std::array<A, N>& a, B b) noexcept {
        return elementwiseInPlaceCore<Op>(std::span<A, N>(a), b);
    }

} // namespace tbx::linalg::detail