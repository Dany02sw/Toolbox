#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <tbx/concepts/arithmetic.hpp>
#include <tbx/linalg/operators/transform_reduce.hpp>
#include <tbx/linalg/operators/unary/square_op.hpp>
#include <tbx/linalg/operators/binary/sum_op.hpp>

namespace tbx::linalg {

    template<concepts::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr auto normL2Squared(std::span<const A, N> a) noexcept {
        return transformReduce<SquareOp, SumOp>(a);
    }

    template<concepts::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr auto normL2Squared(const std::array<A, N>& a) noexcept {
        return transformReduce<SquareOp, SumOp>(a);
    }

    template<concepts::Arithmetic A>
    [[nodiscard]] constexpr auto normL2Squared(A a) noexcept {
        return transformReduce<SquareOp, SumOp>(a);
    }

} // namespace tbx::linalg