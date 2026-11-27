#pragma once

#include <concepts>
#include <array>
#include <cstddef>
#include <cassert>

#include <tbx/concepts/phys/dimension.hpp>
#include <tbx/linalg/operators/reduction.hpp>
#include <tbx/linalg/operators/binary/product_op.hpp>

namespace tbx::io::detail {

    template <std::floating_point Scalar>
    class Grid3D {
        public:
            template <std::size_t D>
                requires concepts::phys::Dimension<D>
            explicit Grid3D(
                const std::array<std::size_t, D>& points,
                const std::array<Scalar, D>&      spacing_input,
                const std::array<Scalar, D>&      origin_input
            ) noexcept :
                tot_num_points_{linalg::reduction<linalg::ProductOp>(points)} {
                extent_.fill(0);
                origin_.fill(Scalar(0));
                spacing_.fill(Scalar(1));
                for (std::size_t d = 0; d < D; ++d) {
                    extent_[d]  = pointsToExtent(points[d]);
                    origin_[d]  = origin_input[d];
                    spacing_[d] = spacing_input[d];
                }
            }

            [[nodiscard]] const std::array<std::size_t, 3>& extent()  const noexcept { return extent_;  }
            [[nodiscard]] const std::array<Scalar, 3>&      spacing() const noexcept { return spacing_; }
            [[nodiscard]] const std::array<Scalar, 3>&      origin()  const noexcept { return origin_;  }
             
            [[nodiscard]] std::size_t extent(std::size_t i)  const noexcept { return extent_[i];  }
            [[nodiscard]] Scalar      spacing(std::size_t i) const noexcept { return spacing_[i]; }
            [[nodiscard]] Scalar      origin(std::size_t i)  const noexcept { return origin_[i];  }

            [[nodiscard]] std::size_t totNumPoints() const noexcept { return tot_num_points_; }

        private:
            const std::size_t          tot_num_points_;
            std::array<std::size_t, 3> extent_;
            std::array<Scalar, 3>      spacing_;
            std::array<Scalar, 3>      origin_;

            [[nodiscard]] static constexpr std::size_t pointsToExtent(std::size_t num_points) noexcept {
                assert(num_points > 0 && "Invalid number of points!");
                return num_points - 1;
            }

    };

} // namespace tbx::io::detail