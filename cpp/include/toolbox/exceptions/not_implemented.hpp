#pragma once

#include <source_location>
#include <string>
#include <stdexcept>

namespace toolbox::except {
    
    /**
    * @brief Exception thrown by function stubs that are declared but not yet
    * implemented. Captures the caller's source location automatically to
    * produce a precise error message without passing __FUNCTION__ by hand.
    */
    class NotImplemented final : public std::logic_error {
        public:
            explicit NotImplemented(
                    const std::source_location& src_path = std::source_location::current()
                ) : std::logic_error(buildErrorMessage(src_path)) {}

        private:
            static std::string buildErrorMessage(const std::source_location& src_path) {
                std::string error_message = "Function ";
                error_message += src_path.function_name();
                error_message += " not yet implemented!";
                return error_message;
            }
    };

} // namespace toolbox::except
