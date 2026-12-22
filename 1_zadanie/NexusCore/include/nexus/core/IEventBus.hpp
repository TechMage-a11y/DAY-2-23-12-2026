#pragma once
#include "Types.hpp"
#include <functional>
#include <string>

namespace nexus::core {

    using EventHandler = std::function<void(const DomainEvent&)>;

    class IEventBus {
    public:
        virtual ~IEventBus() = default;
        virtual void subscribe(const std::string& topic, EventHandler handler) = 0;
        virtual void publish(const DomainEvent& event) = 0;
    };

} // namespace nexus::core
