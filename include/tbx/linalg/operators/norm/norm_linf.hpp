#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <tbx/concepts/arithmetic.hpp>
#include <tbx/linalg/operators/transform_reduce.hpp>
#include <tbx/linalg/operators/unary/abs_op.hpp>
#include <tbx/linalg/operators/binary/max_op.hpp>

namespace tbx::linalg {

    template<concepts::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr auto normLInf(std::span<const A, N> a) noexcept {
        return transformReduce<AbsOp, MaxOp>(a);
    }

    template<concepts::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr auto normLInf(const std::array<A, N>& a) noexcept {
        return transformReduce<AbsOp, MaxOp>(a);
    }

    template<concepts::Arithmetic A>
    [[nodiscard]] constexpr auto normLInf(A a) noexcept {
        return transformReduce<AbsOp, MaxOp>(a);
    }

} // namespace tbx::linalg