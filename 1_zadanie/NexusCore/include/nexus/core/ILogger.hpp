#pragma once
#include <string_view>

namespace nexus::core {

    enum class LogLevel { Info, Warn, Error };

    class ILogger {
    public:
        virtual ~ILogger() = default;
        virtual void log(LogLevel level, std::string_view module, std::string_view message) = 0;
    };

} // namespace nexus::core
