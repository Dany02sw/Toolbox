#pragma once

namespace toolbox {

    /**
    * Compute numerator/denominator as a compile-time constant of type T.
    * Useful for exact fractions (e.g. lattice weights) without relying on
    * implicit integer-division truncation.
    */
    template<typename T>
    constexpr T frac(const int numerator, const int denominator) noexcept {
        return T(numerator) / denominator;
    }

} // namespace toolbox