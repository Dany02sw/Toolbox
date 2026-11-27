#pragma once

#include <filesystem>
#include <stdexcept>
#include <string_view>


namespace tbx::fs {

    /// @details Walks up from the current working directory until a file named marker_name is found.
    [[nodiscard]] inline std::filesystem::path findProjectRoot(std::string_view marker_name) {
        std::filesystem::path dir = std::filesystem::current_path();
        while (!std::filesystem::exists(dir / marker_name)) {
            const std::filesystem::path parent = dir.parent_path();
            if (parent == dir)
                throw std::runtime_error(
                    "Could not locate project root: no '" + std::string(marker_name) +
                    "' found above " + std::filesystem::current_path().string()
                );
            dir = parent;
        }
        return dir;
    }

} // namespace tbx::fs