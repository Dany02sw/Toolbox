#pragma once

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include <mbc/alias.hpp>

namespace mbc::bench::utils {

    /**
     * @brief Online aggregate statistics (Welford's algorithm) for a single named section.
     */
    struct ProfileStats {
        std::size_t calls = 0;
        Real total = 0.0;
        Real min = std::numeric_limits<Real>::max();
        Real max = std::numeric_limits<Real>::lowest();

        /// @brief Updates count/total/min/max and the running mean/variance.
        void add(Real elapsed) noexcept {
            ++calls;
            total += elapsed;
            min = std::min(min, elapsed);
            max = std::max(max, elapsed);

            // Welford's online update: numerically stable even after many small updates
            const Real delta = elapsed - mean_;
            mean_ += delta / static_cast<Real>(calls);
            m2 += delta * (elapsed - mean_);
        }

        [[nodiscard]] Real mean() const noexcept { return mean_; }
        [[nodiscard]] Real variance() const noexcept {
            return calls > 1 ? m2 / static_cast<Real>(calls - 1) : 0.0;
        }
        [[nodiscard]] Real stddev() const noexcept { return std::sqrt(variance()); }

        private:
            Real mean_ = 0.0;
            Real m2 = 0.0;
    };

    /**
     * @brief Instance-based profiler for timing named code sections.
     *
     * @details Accumulates wall-clock statistics per section name (call count,
     * total/mean/stddev/min/max) and prints a report sorted by total time, so the
     * dominant contributors stand out immediately. Time a callable with measure(),
     * or an arbitrary block by instantiating a Scoped guard directly in that scope.
     *
     * @note Wall-clock only: it won't tell you about cache misses, branch
     * mispredictions or hidden allocations. Use an external tool for that (see chat).
     * @note Not thread-safe: concurrent record() calls on the same instance from
     * multiple threads need external synchronization.
     */
    class Profiler {
        public:
            using Clock = std::chrono::steady_clock;

            /**
             * @brief Times a callable and accumulates the elapsed time under a section name.
             * @param name Section identifier; repeated calls with the same name accumulate.
             * @param function Callable to invoke and time.
             * @return Whatever function() returns.
             */
            template <typename F>
            decltype(auto) measure(std::string_view name, F&& function) {
                Scoped timer(*this, name);
                return std::forward<F>(function)();
            }

            /**
             * @brief Times a callable over multiple repetitions, accumulating elapsed
             * time under a section name so that mean/stddev/min/max become meaningful.
             * @param name Section identifier; repeated calls with the same name accumulate.
             * @param number_of_calls How many times to invoke function(), each timed separately.
             * @param function Callable to invoke and time on each repetition.
             */
            template <typename F>
            void measureRepeatedTimes(std::string_view name, std::size_t number_of_calls, F&& function) {
                for(std::size_t i = 0; i < number_of_calls; ++i) {
                    Scoped timer(*this, name);
                    function();
                }
            }

            /// @brief RAII guard: adds the elapsed wall-clock time to `name` on destruction.
            class Scoped {
                public:
                    Scoped(Profiler& owner_, std::string_view name) :
                        owner(owner_),
                        section(name),
                        start(Clock::now()) {}

                    ~Scoped() {
                        const std::chrono::duration<Real> elapsed = Clock::now() - start;
                        owner.record(section, elapsed.count());
                    }

                    Scoped(const Scoped&) = delete;
                    Scoped& operator=(const Scoped&) = delete;

                private:
                    Profiler& owner;
                    std::string section;
                    Clock::time_point start;
            };

            /// @brief Prints all recorded sections, sorted by total time descending.
            void report(std::ostream& os = std::cout) const {
                if(stats.empty()) return;

                std::vector<std::pair<std::string, ProfileStats>> entries(stats.begin(), stats.end());
                std::sort(entries.begin(), entries.end(), [](const auto& a, const auto& b) {
                    return a.second.total > b.second.total;
                });

                const Real grand_total = std::accumulate(entries.begin(), entries.end(), Real(0),
                    [](Real acc, const auto& e) { return acc + e.second.total; });

                // Size the name column to the longest section name, otherwise long identifiers
                // overflow the fixed width and shift every following column out of alignment.
                std::size_t name_width = std::string_view("Section").size();
                for(const auto& [name, s] : entries)
                    name_width = std::max(name_width, name.size());
                name_width += 2;

                os << std::left  << std::setw(static_cast<int>(name_width)) << "Section"
                << std::right << std::setw(10) << "Calls"
                << std::setw(12) << "Total(s)"
                << std::setw(9)  << "%"
                << std::setw(12) << "Mean(s)"
                << std::setw(12) << "Stddev(s)"
                << std::setw(12) << "Min(s)"
                << std::setw(12) << "Max(s)" << '\n';

                for(const auto& [name, s] : entries) {
                    os << std::left  << std::setw(static_cast<int>(name_width)) << name
                    << std::right << std::setw(10) << s.calls
                    << std::setw(12) << std::fixed << std::setprecision(4) << s.total
                    << std::setw(8)  << std::setprecision(1)
                    << (grand_total > 0 ? 100.0 * s.total / grand_total : 0.0) << '%'
                    << std::setw(12) << std::setprecision(6) << s.mean()
                    << std::setw(12) << s.stddev()
                    << std::setw(12) << s.min
                    << std::setw(12) << s.max << '\n';
                }

                os << "\nBottleneck: " << entries.front().first << " ("
                << std::setprecision(1) << std::fixed
                << (grand_total > 0 ? 100.0 * entries.front().second.total / grand_total : 0.0)
                << "% of total)\n";
            }

            /// @brief Clears all accumulated statistics.
            void reset() { stats.clear(); }

        private:
            std::unordered_map<std::string, ProfileStats> stats;

            void record(const std::string& name, Real elapsed) { stats[name].add(elapsed); }
    };

} // namespace mbc::bench::utils