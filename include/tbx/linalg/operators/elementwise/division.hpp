#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <tbx/linalg/operators/binary/division_op.hpp>
#include <tbx/linalg/operators/elementwise/detail/elementwise_core.hpp>

namespace tbx::linalg {

    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator/(std::span<const A, N> a, std::span<const B, N> b) noexcept {
        return detail::elementwiseCore<DivisionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator/(const std::array<A, N>& a, const std::array<B, N>& b) noexcept {
        return detail::elementwiseCore<DivisionOp>(a, b);
    }
    


    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator/(std::span<const A, N> a, B b) noexcept {
        return detail::elementwiseCore<DivisionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator/(const std::array<A, N>& a, B b) noexcept {
        return detail::elementwiseCore<DivisionOp>(a, b);
    }



    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator/(A a, std::span<const B, N> b) noexcept {
        return detail::elementwiseCore<DivisionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto operator/(A a, const std::array<B, N>& b) noexcept {
        return detail::elementwiseCore<DivisionOp>(a, b);
    }

} // namespace tbx::linalg