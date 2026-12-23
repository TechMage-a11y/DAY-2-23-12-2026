#pragma once
#include "nexus/core/IPlugin.hpp"
#include <optional>

namespace nexus::plugins {

    class MetricsCollectorPlugin final : public core::IPlugin {
    public:
        std::string_view name() const noexcept override { return "MetricsCollectorPlugin"; }
        void initialize(core::IEventBus& bus, core::ILogger& logger) override;
        void shutdown() override;

    private:
        core::ILogger* logger_ = nullptr;
        int registeredDevices_ = 0;
        int telemetryPackets_ = 0;
        std::optional<double> minTemp_;
        std::optional<double> maxTemp_;
    };

}