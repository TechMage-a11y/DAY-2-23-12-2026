#include "nexus/plugins/MetricsCollectorPlugin.hpp"
#include <algorithm>
#include <sstream>
#include <string>

namespace nexus::plugins {

    void MetricsCollectorPlugin::initialize(core::IEventBus& bus, core::ILogger& logger) {
        logger_ = &logger;
        logger_->log(core::LogLevel::Info, name(), "Инициализация плагина сбора статистики");

        bus.subscribe("device.registered", [this](const core::DomainEvent&) {
            ++registeredDevices_;
            });

        bus.subscribe("telemetry.updated", [this](const core::DomainEvent& ev) {
            auto sep = ev.payload.find(':');
            if (sep == std::string::npos) return;

            double temp = std::stod(ev.payload.substr(sep + 1));
            ++telemetryPackets_;

            if (!minTemp_.has_value() || temp < *minTemp_) minTemp_ = temp;
            if (!maxTemp_.has_value() || temp > *maxTemp_) maxTemp_ = temp;
            });
    }

    void MetricsCollectorPlugin::shutdown() {
        if (!logger_) return;

        std::ostringstream report;
        report << "Итоговая статистика -> Устройств: " << registeredDevices_
            << ", Пакетов: " << telemetryPackets_;

        if (minTemp_.has_value() && maxTemp_.has_value()) {
            report << ", Температура (min/max): " << *minTemp_ << " / " << *maxTemp_ << " C";
        }
        else {
            report << ", Температура: нет данных";
        }

        logger_->log(core::LogLevel::Info, name(), report.str());
    }

}