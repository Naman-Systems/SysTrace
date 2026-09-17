cmake_minimum_required(VERSION 3.20)
project(SysTrace VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
    GIT_TAG        v5.0.0
)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog
    GIT_TAG        v1.13.0
)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json
    GIT_TAG        v3.11.3
)

set(FETCHCONTENT_UPDATES_DISCONNECTED ON)
FetchContent_MakeAvailable(ftxui spdlog nlohmann_json)

add_executable(systrace
    src/main.cpp
    src/CLI.cpp
    src/Process.cpp
    src/Statistics.cpp
    src/SyscallTable.cpp
    src/TraceEventBus.cpp
    src/Tracer.cpp
    src/TracerFactory.cpp
    src/Commands.cpp
    src/SysTraceController.cpp
    src/Dashboard.cpp
    src/Exporter.cpp
)

target_include_directories(systrace PRIVATE include)

target_link_libraries(systrace PRIVATE
    ftxui::component
    ftxui::dom
    ftxui::screen
    spdlog::spdlog
    nlohmann_json::nlohmann_json
)

target_compile_options(systrace PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
include(CTest)

add_executable(StatisticsTest
    tests/StatisticsTest.cpp
    src/Statistics.cpp
    src/SyscallTable.cpp
)
target_include_directories(StatisticsTest PRIVATE include)
target_link_libraries(StatisticsTest PRIVATE spdlog::spdlog nlohmann_json::nlohmann_json)
target_compile_options(StatisticsTest PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME StatisticsTest COMMAND StatisticsTest)

add_executable(SyscallTableTest
    tests/SyscallTableTest.cpp
    src/SyscallTable.cpp
)
target_include_directories(SyscallTableTest PRIVATE include)
target_compile_options(SyscallTableTest PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME SyscallTableTest COMMAND SyscallTableTest)

add_executable(MockTracerTest
    tests/MockTracerTest.cpp
    src/Statistics.cpp
    src/SyscallTable.cpp
    src/TraceEventBus.cpp
)
target_include_directories(MockTracerTest PRIVATE include tests)
target_link_libraries(MockTracerTest PRIVATE spdlog::spdlog nlohmann_json::nlohmann_json)
target_compile_options(MockTracerTest PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME MockTracerTest COMMAND MockTracerTest)

add_executable(EventBusTest
    tests/EventBusTest.cpp
    src/TraceEventBus.cpp
)
target_include_directories(EventBusTest PRIVATE include tests)
target_link_libraries(EventBusTest PRIVATE spdlog::spdlog)
target_compile_options(EventBusTest PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME EventBusTest COMMAND EventBusTest)

add_executable(CommandTest
    tests/CommandTest.cpp
    src/Commands.cpp
    src/Exporter.cpp
    src/Statistics.cpp
    src/SyscallTable.cpp
)
target_include_directories(CommandTest PRIVATE include tests)
target_link_libraries(CommandTest PRIVATE spdlog::spdlog nlohmann_json::nlohmann_json)
target_compile_options(CommandTest PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME CommandTest COMMAND CommandTest)
