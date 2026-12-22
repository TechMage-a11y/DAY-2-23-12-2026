#include "nexus/infra/SyncEventBus.hpp"

namespace nexus::infra {

    void SyncEventBus::subscribe(const std::string& topic, core::EventHandler handler) {
        std::lock_guard<std::mutex> lock(mtx_);
        subscribers_[topic].push_back(std::move(handler));
    }

    void SyncEventBus::publish(const core::DomainEvent& event) {
        std::vector<core::EventHandler> handlersCopy;
        {
            std::lock_guard<std::mutex> lock(mtx_);
            auto it = subscribers_.find(event.topic);
            if (it == subscribers_.end()) return;
            handlersCopy = it->second; // Копируем, чтобы избежать deadlock при вложенных событиях
        }
        for (const auto& handler : handlersCopy) {
            handler(event);
        }
    }

} // namespace nexus::infra