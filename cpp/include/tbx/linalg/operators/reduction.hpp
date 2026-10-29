#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <tbx/linalg/operators/detail/concepts.hpp>
#include <tbx/linalg/operators/transform_reduce.hpp>
#include <tbx/linalg/operators/unary/identity_op.hpp>

namespace tbx::linalg {

    template<typename Op, typename T, std::size_t N>
    [[nodiscard]] constexpr T reduction(std::span<const T, N> a) noexcept {
        return transformReduce<IdentityOp, Op>(a);
    }

    template<typename Op, typename T, std::size_t N>
    [[nodiscard]] constexpr T reduction(const std::array<T, N>& a) noexcept {
        return reduction<Op>(std::span<const T, N>(a));
    }

} // namespace tbx::linalg