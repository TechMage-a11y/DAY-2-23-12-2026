#pragma once
#include "nexus/core/IPlugin.hpp"

namespace nexus::plugins {

    class ThresholdAlertPlugin final : public core::IPlugin {
    public:
        explicit ThresholdAlertPlugin(double criticalTemp);

        std::string_view name() const noexcept override { return "ThresholdAlertPlugin"; }
        void initialize(core::IEventBus& bus, core::ILogger& logger) override;
        void shutdown() override;

    private:
        double criticalTemp_;
        core::ILogger* logger_ = nullptr;
    };

} // namespace nexus::plugins