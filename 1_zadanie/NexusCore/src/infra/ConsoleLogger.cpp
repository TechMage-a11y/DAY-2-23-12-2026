#include "nexus/infra/ConsoleLogger.hpp"
#include <iostream>

namespace nexus::infra {

    void ConsoleLogger::log(core::LogLevel level, std::string_view module, std::string_view message) {
        std::lock_guard<std::mutex> lock(mtx_);
        const char* tag = "[INFO]";
        if (level == core::LogLevel::Warn) tag = "[WARN]";
        else if (level == core::LogLevel::Error) tag = "[ERR ]";

        std::cout << tag << " [" << module << "] " << message << '\n';
    }

} // namespace nexus::infra