#pragma once

#include <tbx/concepts/arithmetic.hpp>
#include <tbx/linalg/detail/type_traits.hpp>

namespace tbx::linalg {

    struct DivisionOp {
        template <concepts::Arithmetic A, concepts::Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            using R = detail::DivisionCommonType<A, B>;
            return static_cast<R>(a) / static_cast<R>(b);
        }
    };

} // namespace tbx::linalg