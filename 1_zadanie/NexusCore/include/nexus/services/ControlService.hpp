#pragma once
#include "nexus/core/IRepository.hpp"
#include "nexus/core/ICommandDispatcher.hpp"
#include "nexus/core/IEventBus.hpp"
#include "nexus/core/ILogger.hpp"

namespace nexus::services {

    class ControlService {
    public:
        ControlService(core::IDeviceRepository& repo,
            core::ICommandDispatcher& dispatcher,
            core::IEventBus& bus,
            core::ILogger& logger);

        core::Result<void> sendCommand(const core::DeviceCommand& command);

    private:
        core::IDeviceRepository& repo_;
        core::ICommandDispatcher& dispatcher_;
        core::IEventBus& bus_;
        core::ILogger& logger_;
    };

}