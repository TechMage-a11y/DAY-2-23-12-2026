#pragma once
#include <string>
#include <cstdint>
#include <chrono>

namespace nexus::core {

    enum class DeviceStatus {
        Online,
        Warning,
        Offline
    };

    struct Device {
        std::string id;
        std::string name;
        DeviceStatus status = DeviceStatus::Offline;
        double lastTemperature = 0.0;
    };

    struct TelemetryPacket {
        std::string deviceId;
        double temperature;
        double voltage;
        std::uint64_t timestampMs;
    };

    struct DomainEvent {
        std::string topic;
        std::string payload;
    };

    struct DeviceCommand {
        std::string deviceId;
        std::string commandName;
        std::string issuedBy;
    };
} // namespace nexus::core
