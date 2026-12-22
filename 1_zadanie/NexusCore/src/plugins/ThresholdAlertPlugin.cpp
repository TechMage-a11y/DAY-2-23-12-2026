#include "nexus/plugins/ThresholdAlertPlugin.hpp"
#include <string>

namespace nexus::plugins {

    ThresholdAlertPlugin::ThresholdAlertPlugin(double criticalTemp)
        : criticalTemp_(criticalTemp) {
    }

    void ThresholdAlertPlugin::initialize(core::IEventBus& bus, core::ILogger& logger) {
        logger_ = &logger;
        logger_->log(core::LogLevel::Info, name(), "Инициализация модуля контроля температуры");

        bus.subscribe("telemetry.updated", [this](const core::DomainEvent& ev) {
            auto sep = ev.payload.find(':');
            if (sep == std::string::npos) return;

            std::string devId = ev.payload.substr(0, sep);
            double temp = std::stod(ev.payload.substr(sep + 1));

            if (temp >= criticalTemp_ && logger_) {
                logger_->log(core::LogLevel::Warn, name(),
                    "ТРЕВОГА! Перегрев устройства " + devId + " (" + std::to_string(temp) + " C)");
            }
            });
    }

    void ThresholdAlertPlugin::shutdown() {
        if (logger_) {
            logger_->log(core::LogLevel::Info, name(), "Остановка плагина");
        }
    }

} // namespace nexus::plugins