#include "nexus/services/TelemetryService.hpp"
#include <sstream>

namespace nexus::services {

    TelemetryService::TelemetryService(core::IDeviceRepository& repo,
        core::IEventBus& bus,
        core::ILogger& logger)
        : repo_(repo), bus_(bus), logger_(logger) {
    }

    core::Result<void> TelemetryService::registerDevice(const std::string& id, const std::string& name) {
        core::Device dev{ id, name, core::DeviceStatus::Online, 20.0 };
        auto res = repo_.save(dev);
        if (res.isOk()) {
            logger_.log(core::LogLevel::Info, "TelemetryService", "Зарегистрировано устройство: " + id);
            bus_.publish({ "device.registered", id });
        }
        return res;
    }

    core::Result<void> TelemetryService::processPacket(const core::TelemetryPacket& packet) {
        if (packet.voltage < 0.0 || packet.voltage > 48.0) {
            logger_.log(core::LogLevel::Error, "TelemetryService", "Некорректное напряжение от " + packet.deviceId);
            return core::Result<void>::Fail("Напряжение вне допустимого диапазона");
        }

        auto devRes = repo_.findById(packet.deviceId);
        if (!devRes.isOk()) {
            return core::Result<void>::Fail(devRes.error());
        }

        core::Device dev = devRes.value();
        dev.lastTemperature = packet.temperature;
        dev.status = (packet.temperature > 75.0) ? core::DeviceStatus::Warning : core::DeviceStatus::Online;
        repo_.save(dev);

        std::ostringstream payload;
        payload << packet.deviceId << ":" << packet.temperature;
        bus_.publish({ "telemetry.updated", payload.str() });

        return core::Result<void>::Ok();
    }

} // namespace nexus::services