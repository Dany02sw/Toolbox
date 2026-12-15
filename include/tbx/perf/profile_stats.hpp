#pragma once

#include <cstddef>
#include <algorithm>
#include <limits>
#include <cmath>
#include <concepts>


namespace tbx::perf {

    /// @brief Online aggregate statistics (Welford's algorithm) for a single named section.
    template <std::floating_point T>
    struct ProfileStats {
        public: 
            std::size_t calls = 0;
            T total = zero_;
            T min = std::numeric_limits<T>::max();
            T max = std::numeric_limits<T>::lowest();

            /// @brief Updates count/total/min/max and the running mean/variance.
            void add(T elapsed) noexcept {
                ++calls;
                total += elapsed;
                min = std::min(min, elapsed);
                max = std::max(max, elapsed);

                // Welford's online update: numerically stable even after many small updates
                const T delta = elapsed - mean_;
                mean_ += delta / static_cast<T>(calls);
                m2_ += delta * (elapsed - mean_);
            }

            [[nodiscard]] T mean() const noexcept { return mean_; }
            [[nodiscard]] T variance() const noexcept {
                return calls > 1 ? m2_ / static_cast<T>(calls - 1) : zero_;
            }
            [[nodiscard]] T stddev() const noexcept { return std::sqrt(variance()); }

        private:
            static constexpr T zero_ = T(0);
            T mean_ = zero_;
            T m2_   = zero_;
    };


} // namespace tbx::perf