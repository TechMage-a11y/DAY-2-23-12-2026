#pragma once
#include "nexus/core/ILogger.hpp"
#include <mutex>

namespace nexus::infra {

    class ConsoleLogger final : public core::ILogger {
    public:
        void log(core::LogLevel level, std::string_view module, std::string_view message) override;
    private:
        std::mutex mtx_;
    };

} // namespace nexus::infra
