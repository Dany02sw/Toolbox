#pragma once

#include <type_traits>
#include <array>

namespace tbx::linalg::detail {

   template <typename A, typename B>
   using ResultType = std::common_type_t<A, B>;

   template<typename A, typename B>
   using DivisionCommonType = std::common_type_t<ResultType<A, B>, float>;

   template <typename A, typename B, std::size_t N>
   using ArrayResultType = std::array<ResultType<A, B>, N>;

} // namespace tbx::linalg::detail