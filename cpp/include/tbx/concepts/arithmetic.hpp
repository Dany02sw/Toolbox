#pragma once

#include <type_traits>

namespace tbx::concepts {

    template<typename A>
    concept Arithmetic = std::is_arithmetic_v<A>; 

    template<typename A, typename B>
    concept ArithmeticPair = Arithmetic<A> && Arithmetic<B>;

} // namespace tbx::concepts