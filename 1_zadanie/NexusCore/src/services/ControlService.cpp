#include "nexus/services/ControlService.hpp"

namespace nexus::services {

    ControlService::ControlService(core::IDeviceRepository& repo,
        core::ICommandDispatcher& dispatcher,
        core::IEventBus& bus,
        core::ILogger& logger)
        : repo_(repo), dispatcher_(dispatcher), bus_(bus), logger_(logger) {
    }

    core::Result<void> ControlService::sendCommand(const core::DeviceCommand& command) {
        auto devRes = repo_.findById(command.deviceId);
        if (!devRes.isOk()) {
            logger_.log(core::LogLevel::Error, "ControlService",
                "Отклонена команда '" + command.commandName + "': устройство " + command.deviceId + " не найдено");
            return core::Result<void>::Fail(devRes.error());
        }

        if (devRes.value().status == core::DeviceStatus::Offline) {
            logger_.log(core::LogLevel::Warn, "ControlService",
                "Отклонена команда '" + command.commandName + "': устройство " + command.deviceId + " Offline");
            return core::Result<void>::Fail("Устройство находится в статусе Offline");
        }

        auto dispatchRes = dispatcher_.dispatch(command);
        if (!dispatchRes.isOk()) {
            logger_.log(core::LogLevel::Error, "ControlService",
                "Ошибка отправки команды: " + dispatchRes.error());
            return dispatchRes;
        }

        logger_.log(core::LogLevel::Info, "ControlService",
            "Команда '" + command.commandName + "' отправлена на " + command.deviceId + " пользователем " + command.issuedBy);

        bus_.publish({ "command.dispatched", command.deviceId + ":" + command.commandName + ":" + command.issuedBy });
        return core::Result<void>::Ok();
    }

}