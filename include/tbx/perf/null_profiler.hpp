#pragma once

#include <string_view>
#include <utility>
#include <cstddef>
#include <iostream>
#include <concepts>

namespace tbx::perf {

    template <std::floating_point T>
    struct NullProfiler {
        template <typename F>
        decltype(auto) measure(std::string_view, F&& function) {
            return std::forward<F>(function)();
        }

        template <typename F>
        void measureRepeatedTimes(std::string_view, std::size_t number_of_calls, F&& function) {
            for(std::size_t i = 0; i < number_of_calls; ++i)
                function();
        }

        struct Scoped {
            Scoped(NullProfiler&, std::string_view) noexcept {}
            Scoped(const Scoped&) = delete;
            Scoped& operator=(const Scoped&) = delete;
        };

        [[nodiscard]] std::size_t reportWidth() const noexcept { return 0;    }
        [[nodiscard]] T           totalTime()   const noexcept { return T(0); }

        void report(std::ostream& = std::cout) const {}
        void reset() {}
    };

} // namespace tbx::perf