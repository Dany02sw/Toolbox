#pragma once

#include <cstddef>
#include <span>
#include <array>

#include <tbx/concepts/arithmetic.hpp>
#include <tbx/linalg/operators/concepts.hpp>
#include <tbx/linalg/detail/type_traits.hpp>
#include <tbx/linalg/operators/detail/concepts.hpp>

namespace tbx::linalg {

    template <typename BinaryOp, typename ReductionOp, typename A, typename B, std::size_t N>
        requires
            detail::BinaryOperator<BinaryOp, A, B> &&
            ReductionOperator<ReductionOp, detail::ResultType<A, B>>
    [[nodiscard]] constexpr detail::ResultType<A, B> transformReduce(std::span<const A, N> a, std::span<const B, N> b) noexcept {
        detail::ResultType<A, B> result = ReductionOp::template identity<detail::ResultType<A, B>>();
        for (std::size_t i = 0; i < N; ++i)
            result = ReductionOp::apply(result, BinaryOp::apply(a[i], b[i]));
        return result;
    }
    template <typename BinaryOp, typename ReductionOp, typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto transformReduce(const std::array<A, N>& a, const std::array<B, N>& b) noexcept {
        return transformReduce<BinaryOp, ReductionOp>(std::span<const A, N>(a), std::span<const B, N>(b));
    }



    template <typename UnaryOp, typename ReductionOp, concepts::Arithmetic T, std::size_t N>
        requires detail::UnaryOperator<UnaryOp, T> && ReductionOperator<ReductionOp, T>
    [[nodiscard]] constexpr T transformReduce(std::span<const T, N> a) noexcept {
        T result = ReductionOp::template identity<T>();
        for (std::size_t i = 0; i < N; ++i)
            result = ReductionOp::apply(result, UnaryOp::apply(a[i]));
        return result;
    }
    template <typename UnaryOp, typename ReductionOp, typename T, std::size_t N>
    [[nodiscard]] constexpr T transformReduce(const std::array<T, N>& a) noexcept {
        return transformReduce<UnaryOp, ReductionOp>(std::span<const T, N>(a));
    }



    template <typename UnaryOp, typename ReductionOp, concepts::Arithmetic T>
        requires detail::UnaryOperator<UnaryOp, T>
    [[nodiscard]] constexpr T transformReduce(T a) noexcept {
        return UnaryOp::apply(a);
    }

} // namespace tbx::linalg