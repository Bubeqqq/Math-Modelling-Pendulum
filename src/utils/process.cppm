module;

#include <exception>
#include <iostream>
#include <source_location>

export module utils.process;

namespace process {

    export void log_error(
        const char* err_msg,
        const std::source_location loc = std::source_location::current()
    ) {
        std::cerr << loc.file_name() << ":" << loc.line() << " - " << err_msg << std::endl;
    }

    export [[noreturn]] void panic(
        const char* err_msg,
        const std::source_location loc = std::source_location::current()
    ) {
        log_error(err_msg, loc);
        std::terminate();
    }

    export void assert(
        const bool statement,
        const char* err_msg,
        const std::source_location loc = std::source_location::current()
    ) {
        if (!statement) {
            panic(err_msg, loc);
        }
    }

    export void assert_not(
        const bool statement,
        const char* err_msg,
        const std::source_location loc = std::source_location::current()
    ) {
        if (statement) {
            panic(err_msg, loc);
        }
    }

}
