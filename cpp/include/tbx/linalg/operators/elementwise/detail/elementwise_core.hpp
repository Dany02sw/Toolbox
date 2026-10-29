#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <tbx/linalg/operators/detail/concepts.hpp>

namespace tbx::linalg::detail {


    template<typename Op, typename A, typename B, std::size_t N>
        requires BinaryOperator<Op, A, B>
    [[nodiscard]] constexpr auto elementwiseCore(std::span<const A, N> a, std::span<const B, N> b) noexcept {
        using R = decltype(Op::apply(a[0], b[0]));
        std::array<R, N> result;
        for (std::size_t i = 0; i < N; ++i)
            result[i] = Op::apply(a[i], b[i]);
        return result;
    }
    template<typename Op, typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto elementwiseCore(const std::array<A, N>& a, const std::array<B, N>& b) noexcept {
        return elementwiseCore<Op>(std::span<const A, N>(a), std::span<const B, N>(b));
    }

    

    template<typename Op, typename A, typename B, std::size_t N>
        requires BinaryOperator<Op, A, B>
    [[nodiscard]] constexpr auto elementwiseCore(A a, std::span<const B, N> b) noexcept {
        using R = decltype(Op::apply(a, b[0]));
        std::array<R, N> result;
        for (std::size_t i = 0; i < N; ++i)
            result[i] = Op::apply(a, b[i]);
        return result;
    }
    template<typename Op, typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto elementwiseCore(A a, const std::array<B, N>& b) noexcept {
        return elementwiseCore<Op>(a, std::span<const B, N>(b));
    }



    template<typename Op, typename A, typename B, std::size_t N>
        requires BinaryOperator<Op, A, B>
    [[nodiscard]] constexpr auto elementwiseCore(std::span<const A, N> a, B b) noexcept {
        using R = decltype(Op::apply(a[0], b));
        std::array<R, N> result;
        for (std::size_t i = 0; i < N; ++i)
            result[i] = Op::apply(a[i], b);
        return result;
    }
    template<typename Op, typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto elementwiseCore(const std::array<A, N>& a, B b) noexcept {
        return elementwiseCore<Op>(std::span<const A, N>(a), b);
    }

} // namespace tbx::linalg::detail