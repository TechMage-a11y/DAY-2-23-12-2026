cmake_minimum_required(VERSION 3.16)
project(NexusCore VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 1. Модуль Core (только заголовки / интерфейсы)
add_library(nexus_core INTERFACE)
target_include_directories(nexus_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# 2. Модуль Infrastructure
add_library(nexus_infra STATIC
    src/infra/ConsoleLogger.cpp
    src/infra/FileLogger.cpp
    src/infra/CompositeLogger.cpp
    src/infra/SyncEventBus.cpp
    src/infra/InMemoryDeviceRepo.cpp
    src/infra/MockCommandDispatcher.cpp
)
target_link_libraries(nexus_infra PUBLIC nexus_core)

# 3. Модуль Services (бизнес-логика)
add_library(nexus_services STATIC
    src/services/ControlService.cpp
    src/services/TelemetryService.cpp
)
target_link_libraries(nexus_services PUBLIC nexus_core)

# 4. Модуль Plugins
add_library(nexus_plugins STATIC
    src/plugins/ThresholdAlertPlugin.cpp
    src/plugins/MetricsCollectorPlugin.cpp
)
target_link_libraries(nexus_plugins PUBLIC nexus_core)

# 5. Исполняемый файл (Composition Root)
add_executable(nexus_app src/app/main.cpp)
target_link_libraries(nexus_app PRIVATE
    nexus_core
    nexus_infra
    nexus_services
    nexus_plugins
)

