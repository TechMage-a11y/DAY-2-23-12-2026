#include "nexus/infra/CompositeLogger.hpp"

namespace nexus::infra {

    void CompositeLogger::addLogger(std::shared_ptr<core::ILogger> logger) {
        if (!logger) return;
        std::lock_guard<std::mutex> lock(mtx_);
        loggers_.push_back(std::move(logger));
    }

    void CompositeLogger::log(core::LogLevel level, std::string_view module, std::string_view message) {
        std::lock_guard<std::mutex> lock(mtx_);
        for (const auto& logger : loggers_) {
            logger->log(level, module, message);
        }
    }

}