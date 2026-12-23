#pragma once
#include "Types.hpp"
#include "Result.hpp"

namespace nexus::core {

    class ICommandDispatcher {
    public:
        virtual ~ICommandDispatcher() = default;
        virtual Result<void> dispatch(const DeviceCommand& command) = 0;
    };

}