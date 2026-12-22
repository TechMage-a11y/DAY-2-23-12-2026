#pragma once
#include "nexus/core/IPlugin.hpp"
#include <unordered_map>
#include <typeindex>
#include <memory>
#include <vector>
#include <stdexcept>
#include <utility>

namespace nexus::app {

    class ServiceContainer {
    public:
        template <typename TInterface, typename TImpl, typename... Args>
        TImpl& registerSingleton(Args&&... args) {
            auto instance = std::make_shared<TImpl>(std::forward<Args>(args)...);
            std::shared_ptr<TInterface> ifacePtr = instance;
            services_[std::type_index(typeid(TInterface))] = ifacePtr;
            return *instance;
        }

        template <typename TInterface>
        TInterface& resolve() const {
            auto it = services_.find(std::type_index(typeid(TInterface)));
            if (it == services_.end()) {
                throw std::runtime_error("Сервис не зарегистрирован в контейнере");
            }
            return *std::static_pointer_cast<TInterface>(it->second);
        }

        void addPlugin(std::unique_ptr<core::IPlugin> plugin) {
            plugins_.push_back(std::move(plugin));
        }

        void startPlugins() {
            auto& bus = resolve<core::IEventBus>();
            auto& logger = resolve<core::ILogger>();
            for (auto& p : plugins_) {
                p->initialize(bus, logger);
            }
        }

        void stopPlugins() {
            for (auto it = plugins_.rbegin(); it != plugins_.rend(); ++it) {
                (*it)->shutdown();
            }
        }

    private:
        std::unordered_map<std::type_index, std::shared_ptr<void>> services_;
        std::vector<std::unique_ptr<core::IPlugin>> plugins_;
    };

} // namespace nexus::app