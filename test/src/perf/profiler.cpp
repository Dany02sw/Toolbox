// Times a short section called several times with varying duration, a longer section
// called once, and a section driven through measureRepeatedTimes, then prints the report
// table. Checks visually that calls/mean/stddev/min/max line up and the name column widens
// to fit "boundary_conditions".
#include <chrono>
#include <thread>

#include <tbx/perf/profiler.hpp>

int main() {
    tbx::perf::Profiler<double> profiler;

    // Varying duration -> distinct mean/stddev/min/max
    for(int i = 0; i < 5; ++i) {
        profiler.measure(
            "collision", [i] { std::this_thread::sleep_for(std::chrono::milliseconds(1 + i)); }
        );
    }

    // Single call -> stddev == 0
    profiler.measure(
        "streaming", [] { std::this_thread::sleep_for(std::chrono::milliseconds(8)); }
    );

    // Name longer than "Section" -> exercises the dynamic name-column width
    profiler.measureRepeatedTimes(
        "boundary_conditions", 3, [] { std::this_thread::sleep_for(std::chrono::milliseconds(2)); }
    );

    profiler.report();

    return 0;
}