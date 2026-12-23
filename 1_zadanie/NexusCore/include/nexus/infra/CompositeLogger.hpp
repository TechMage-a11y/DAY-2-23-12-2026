#pragma once
#include "nexus/core/ILogger.hpp"
#include <memory>
#include <mutex>
#include <vector>

namespace nexus::infra {

    class CompositeLogger final : public core::ILogger {
    public:
        void addLogger(std::shared_ptr<core::ILogger> logger);
        void log(core::LogLevel level, std::string_view module, std::string_view message) override;

    private:
        std::vector<std::shared_ptr<core::ILogger>> loggers_;
        std::mutex mtx_;
    };

}