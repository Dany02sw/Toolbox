#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <tbx/linalg/detail/type_traits.hpp>
#include <tbx/linalg/operators/detail/concepts.hpp>
#include <tbx/linalg/operators/transform_reduce.hpp>
#include <tbx/linalg/operators/binary/product_op.hpp>
#include <tbx/linalg/operators/binary/sum_op.hpp>

namespace tbx::linalg {

    template<typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto inner(std::span<const A, N> a, std::span<const B, N> b) noexcept {
        return transformReduce<ProductOp, SumOp>(a, b);
    }
    

    template<typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto inner(const std::array<A,N>& a, const std::array<B,N>& b) noexcept {
        return transformReduce<ProductOp, SumOp>(a, b);
    }


    template<typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto dot(const std::array<A,N>& a, const std::array<B,N>& b) noexcept {
        return transformReduce<ProductOp, SumOp>(a, b);
    }

} // namespace tbx::linalg