#pragma once

#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef _WIN32
#include <sys/wait.h>
#endif

namespace toolbox::process {

    namespace detail {

    /// Decode the raw std::system() status into the actual process exit code.
    inline int exit_code_from_system_status(int status) {
        #ifdef _WIN32
            return status; // on Windows, std::system() already returns the exit code directly
        #else
            if (WIFEXITED(status)) {
                return WEXITSTATUS(status);
            }
            return status; // killed by signal or similar: no meaningful exit code to extract
        #endif
        }

    } // namespace detail

    /**
    * Invoke an external command as a subprocess and wait for it to complete.
    *
    * Meant for infrequent, out-of-hot-path calls (validation scripts, CLI
    * tooling) — NOT for anything performance-sensitive: every call pays full
    * process-spawn cost, irrelevant once per run but dominant in a tight loop.
    *
    * Requires `command` to be resolvable (on PATH, or an absolute/relative
    * path) in the environment running the caller. Throws std::runtime_error
    * if the command exits non-zero.
    */
    inline void call_external_tool(const std::string& command, const std::vector<std::string>& args = {}) {
        std::ostringstream cmd;
        cmd << command;
        for (const auto& a : args) {
            cmd << " \"" << a << "\"";
        }
        const int raw_status = std::system(cmd.str().c_str());
        const int exit_code  = detail::exit_code_from_system_status(raw_status);
        if (exit_code != 0) {
            throw std::runtime_error(
                "toolbox::call_external_tool: '" + cmd.str() + "' exited with code " + std::to_string(exit_code)
            );
        }
    }

} // namespace toolbox::process