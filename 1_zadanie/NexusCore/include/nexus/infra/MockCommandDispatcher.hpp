#pragma once
#include "nexus/core/ICommandDispatcher.hpp"

namespace nexus::infra {

    class MockCommandDispatcher final : public core::ICommandDispatcher {
    public:
        core::Result<void> dispatch(const core::DeviceCommand& command) override;
    };

}