#include "nexus/app/ServiceContainer.hpp"
#include "nexus/infra/FileLogger.hpp"
#include "nexus/infra/SyncEventBus.hpp"
#include "nexus/infra/InMemoryDeviceRepo.hpp"
#include "nexus/services/TelemetryService.hpp"
#include "nexus/plugins/ThresholdAlertPlugin.hpp"
#include "nexus/plugins/MetricsCollectorPlugin.hpp"
#include "nexus/infra/ConsoleLogger.hpp"
#include "nexus/infra/CompositeLogger.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    using namespace nexus;

    // 1. Создание контейнера и регистрация инфраструктурных модулей
    app::ServiceContainer container;
    auto& logger = container.registerSingleton<core::ILogger, infra::CompositeLogger>();
    logger.addLogger(std::make_shared<infra::ConsoleLogger>());
    logger.addLogger(std::make_shared<infra::FileLogger>("nexus.log"));

    auto& bus = container.registerSingleton<core::IEventBus, infra::SyncEventBus>();
    auto& repo = container.registerSingleton<core::IDeviceRepository, infra::InMemoryDeviceRepo>();

    // 2. Регистрация сервисов бизнес-логики
    auto& telemetry = container.registerSingleton<services::TelemetryService, services::TelemetryService>(
        repo, bus, logger
    );

    // 3. Подключение независимых плагинов
    container.addPlugin(std::make_unique<plugins::ThresholdAlertPlugin>(80.0));
    container.addPlugin(std::make_unique<plugins::MetricsCollectorPlugin>());
    container.startPlugins();

    // 4. Выполнение рабочего сценария приложения
    telemetry.registerDevice("SRV-01", "Главный вычислительный узел");
    telemetry.processPacket({ "SRV-01", 45.2, 12.1, 1700000100 });
    telemetry.processPacket({ "SRV-01", 84.7, 12.0, 1700000200 }); // Вызовет срабатывание плагина

    // 5. Корректное завершение работы модулей
    container.stopPlugins();
    return 0;
}