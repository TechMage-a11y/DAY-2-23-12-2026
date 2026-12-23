#include "nexus/infra/MockCommandDispatcher.hpp"
#include <iostream>

namespace nexus::infra {

    core::Result<void> MockCommandDispatcher::dispatch(const core::DeviceCommand& command) {
        std::cout << "[MOCK NET] Отправка команды '" << command.commandName
            << "' на устройство " << command.deviceId
            << " (инициатор: " << command.issuedBy << ")\n";
        return core::Result<void>::Ok();
    }

}