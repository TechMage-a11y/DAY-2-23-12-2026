#pragma once
#include "nexus/core/IEventBus.hpp"
#include <unordered_map>
#include <vector>
#include <mutex>

namespace nexus::infra {

    class SyncEventBus final : public core::IEventBus {
    public:
        void subscribe(const std::string& topic, core::EventHandler handler) override;
        void publish(const core::DomainEvent& event) override;
    private:
        std::mutex mtx_;
        std::unordered_map<std::string, std::vector<core::EventHandler>> subscribers_;
    };

} // namespace nexus::infra