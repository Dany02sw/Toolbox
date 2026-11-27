#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <tbx/concepts/arithmetic.hpp>
#include <tbx/linalg/operators/transform_reduce.hpp>
#include <tbx/linalg/operators/unary/abs_op.hpp>
#include <tbx/linalg/operators/binary/sum_op.hpp>

namespace tbx::linalg {

    template<concepts::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr auto normL1(std::span<const A, N> a) noexcept {
        return transformReduce<AbsOp, SumOp>(a);
    }

    template<concepts::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr auto normL1(const std::array<A, N>& a) noexcept {
        return transformReduce<AbsOp, SumOp>(a);
    }

    template<concepts::Arithmetic A>
    [[nodiscard]] constexpr auto normL1(A a) noexcept {
        return transformReduce<AbsOp, SumOp>(a);
    }

} // namespace tbx::linalg