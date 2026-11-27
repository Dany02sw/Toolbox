#pragma once

#include <concepts>

#include <tbx/concepts/arithmetic.hpp>
#include <tbx/linalg/operators/detail/concepts.hpp>

namespace tbx::linalg {      

    template <typename Op, typename T>
    concept ReductionOperator =
        detail::BinaryOperator<Op, T, T> &&
        requires (T a, T b) {
            { Op::apply(a, b) }            noexcept -> std::convertible_to<T>;
            { Op::template identity<T>() } noexcept -> std::same_as<T>;
        };

} // namespace tbx::linalg