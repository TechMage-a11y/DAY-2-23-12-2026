#pragma once
#include "nexus/core/IRepository.hpp"
#include "nexus/core/IEventBus.hpp"
#include "nexus/core/ILogger.hpp"

namespace nexus::services {

    class TelemetryService {
    public:
        TelemetryService(core::IDeviceRepository& repo,
            core::IEventBus& bus,
            core::ILogger& logger);

        core::Result<void> registerDevice(const std::string& id, const std::string& name);
        core::Result<void> processPacket(const core::TelemetryPacket& packet);

    private:
        core::IDeviceRepository& repo_;
        core::IEventBus& bus_;
        core::ILogger& logger_;
    };

} // namespace nexus::services