#pragma once

#include <concepts>

#include <tbx/concepts/arithmetic.hpp>

namespace tbx::linalg::detail {
    
    template <typename Op, typename A, typename B>
    concept BinaryOperator =
        concepts::ArithmeticPair<A, B> && 
        requires(A a, B b) {
            { Op::apply(a, b) } noexcept;
        };
        

    template <typename Op, typename T>
    concept ReductionOperator =
        BinaryOperator<Op, T, T> &&
        requires (T a, T b) {
            { Op::apply(a, b) }            noexcept -> std::convertible_to<T>;
            { Op::template identity<T>() } noexcept -> std::same_as<T>;
        };

    
    template <typename Op, typename T> 
    concept UnaryOperator = 
        concepts::Arithmetic<T> &&
        requires(T a) {
            { Op::apply(a) } noexcept -> std::convertible_to<T>;
        };

} // namespace tbx::linalg::detail