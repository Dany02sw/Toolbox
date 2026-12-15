#pragma once

#include <string_view>
#include <utility>
#include <cstddef>
#include <iostream>
#include <chrono>
#include <numeric>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <functional>
#include <unordered_map>
#include <concepts>
#include <array>

#include <tbx/perf/null_profiler.hpp>
#include <tbx/perf/profile_stats.hpp>
#include <tbx/utils/transparent_string_hash.hpp>
#include <tbx/math/percent_of.hpp>
#include <tbx/io/formatting/format_fixed.hpp>

namespace tbx::perf {

    template <std::floating_point T>
    class Profiler {
        public:
            using Clock = std::chrono::steady_clock;

            template <typename F>
            decltype(auto) measure(std::string_view name, F&& function) {
                Scoped timer(*this, name);
                return std::forward<F>(function)();
            }

            template <typename F>
            void measureRepeatedTimes(std::string_view name, std::size_t number_of_calls, F&& function) {
                for(std::size_t i = 0; i < number_of_calls; ++i) {
                    Scoped timer(*this, name);
                    function();
                }
            }

            class Scoped {
                public:
                    Scoped(Profiler& owner, std::string_view name) noexcept :
                        owner_(owner), section_(name), start_(Clock::now()) {}

                    ~Scoped() {
                        const std::chrono::duration<T> elapsed = Clock::now() - start_;
                        owner_.record(section_, elapsed.count());
                    }

                    Scoped(const Scoped&) = delete;
                    Scoped& operator=(const Scoped&) = delete;

                private:
                    Profiler& owner_;
                    std::string_view section_;
                    Clock::time_point start_;
            };


            [[nodiscard]] std::size_t reportWidth() const noexcept {
                return stats_.empty() ? 0 : nameColumnWidth() + kFixedColumnsWidth;
            }
            [[nodiscard]] T totalTime() const noexcept {
                return std::accumulate(
                    stats_.begin(), stats_.end(), T(0),
                    [](T acc, const auto& e) { return acc + e.second.total; }
                );
            }


            void report(std::ostream& os = std::cout) const {
                if(stats_.empty()) return;

                std::vector<std::pair<std::string, ProfileStats<T>>> entries(stats_.begin(), stats_.end());
                std::sort(
                    entries.begin(), entries.end(),
                    [](const auto& a, const auto& b) { return a.second.total > b.second.total; }
                );

                const T grand_total = totalTime();
                const std::size_t name_width = nameColumnWidth();

                static constexpr std::array<std::string_view, 7> kHeaderCells = {
                    "Calls", "Total(s)", "%", "Mean(s)", "Stddev(s)", "Min(s)", "Max(s)"
                };
                printRow(os, name_width, "Section", kHeaderCells);

                for(const auto& [name, s] : entries) {
                    const std::array<std::string, 7> cells = {
                        std::to_string(s.calls),
                        io::formatFixed(s.total, 4),
                        io::formatFixed(math::percentOf(s.total, grand_total), 1) + '%',
                        io::formatFixed(s.mean(),   6),
                        io::formatFixed(s.stddev(), 6),
                        io::formatFixed(s.min,      6),
                        io::formatFixed(s.max,      6)
                    };
                    printRow(os, name_width, name, cells);
                }

                os << std::string(name_width + kFixedColumnsWidth, '-') << '\n';

                const std::array<std::string, 3> total_cells = {
                    std::string{},
                    io::formatFixed(grand_total, 4),
                    io::formatFixed(math::percentOf(grand_total, grand_total), 1) + '%'
                };
                printRow(os, name_width, "Total", total_cells);

                os << "\nBottleneck: " << entries.front().first << " ("
                << io::formatFixed(math::percentOf(entries.front().second.total, grand_total), 1)
                << "% of total)\n";
            }

            /// @brief Clears all accumulated statistics.
            void reset() { stats_.clear(); }

        private:
            std::unordered_map<std::string, ProfileStats<T>, utils::TransparentStringHash, std::equal_to<>> stats_;
            static constexpr std::array<int, 7> kColumnWidths = {10, 12, 9, 12, 12, 12, 12};
            static constexpr std::size_t kFixedColumnsWidth =
                std::accumulate(kColumnWidths.begin(), kColumnWidths.end(), std::size_t{0});

            template <typename Container>
            static void printRow(std::ostream& os, std::size_t name_width, std::string_view name, const Container& cells) {
                os << std::left << std::setw(static_cast<int>(name_width)) << name << std::right;
                std::size_t i = 0;
                for(const auto& cell : cells)
                    os << std::setw(kColumnWidths[i++]) << cell;
                os << '\n';
            }

            void record(std::string_view name, T elapsed) {
                auto it = stats_.find(name);
                if(it == stats_.end())
                    it = stats_.emplace(std::string(name), ProfileStats<T>{}).first;
                it->second.add(elapsed);
            }

            [[nodiscard]] std::size_t nameColumnWidth() const noexcept {
                std::size_t width = std::string_view("Section").size();
                for (const auto& [name, s] : stats_)
                    width = std::max(width, name.size());
                return width + 2;
            }
    };

} // namespace tbx::perf