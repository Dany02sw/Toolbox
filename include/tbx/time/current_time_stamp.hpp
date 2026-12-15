#pragma once

#include <cstddef>
#include <chrono>
#include <ctime>
#include <sstream>
#include <cassert>
#include <iomanip>
#include <string>

namespace tbx::time {

    inline constexpr std::size_t kTimestampSize = 19;

    inline std::string currentTimestamp() {
        const auto now = std::chrono::system_clock::now();
        const std::time_t time = std::chrono::system_clock::to_time_t(now);

        std::tm tm{};
    #ifdef _WIN32
        localtime_s(&tm, &time);       // Windows: (tm*, time_t*)
    #else
        localtime_r(&time, &tm);       // POSIX: (time_t*, tm*)
    #endif

        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d_%H-%M-%S");
        std::string timestamp = oss.str();
        assert(timestamp.size() == kTimestampSize && "Timestamp has wrong size. It should be 19!");

        return timestamp;
    }


} // namespace tbx::time