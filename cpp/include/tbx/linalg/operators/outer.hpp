#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <tbx/concepts/arithmetic.hpp>
#include <tbx/linalg/matrix.hpp>
#include <tbx/linalg/detail/type_traits.hpp>

namespace tbx::linalg {
    
    template<concepts::Arithmetic A, concepts::Arithmetic B, std::size_t R, std::size_t C>
    [[nodiscard]] constexpr Matrix<detail::ResultType<A, B>, R, C> outer(
        std::span<const A, R> a,
        std::span<const B, C> b
    ) noexcept {
        Matrix<detail::ResultType<A, B>, R, C> result{};
        for(std::size_t i = 0; i < R; ++i)
            for(std::size_t j = 0; j < C; ++j)
                result(i, j) = a[i] * b[j];

        return result;
    }


    template<concepts::Arithmetic A, concepts::Arithmetic B, std::size_t R, std::size_t C>
    [[nodiscard]] constexpr Matrix<detail::ResultType<A, B>, R, C> outer(
        const std::array<A, R>& a,
        const std::array<B, C>& b
    ) noexcept {
        return outer(std::span<const A, R>(a), std::span<const B, C>(b));
    }
    
} // namespace tbx::linalg