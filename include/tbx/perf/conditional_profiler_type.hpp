#pragma once

#include <type_traits>
#include <concepts>

#include <tbx/perf/profiler.hpp>
#include <tbx/perf/null_profiler.hpp>

namespace tbx::perf {

    template <bool IsProfilingActive, std::floating_point T>
    using ConditionalProfilerType = std::conditional_t<IsProfilingActive, Profiler<T>, NullProfiler<T>>;

} // namespace tbx::perf