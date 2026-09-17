cmake_minimum_required(VERSION 3.20)

project(
    SysTrace
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# --------------------------------------------------
# FTXUI
# --------------------------------------------------

FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG v5.0.0
)

FetchContent_MakeAvailable(ftxui)

# --------------------------------------------------
# spdlog
# --------------------------------------------------

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.14.1
)

FetchContent_MakeAvailable(spdlog)

# --------------------------------------------------
# nlohmann/json
# --------------------------------------------------

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)

FetchContent_MakeAvailable(json)

# --------------------------------------------------
# Source files
# --------------------------------------------------

set(SOURCES

    src/main.cpp

    src/process/Process.cpp

    src/syscall/SyscallTable.cpp

    src/statistics/Statistics.cpp

    src/observer/TraceEventBus.cpp

    src/tracer/PtraceTracer.cpp
    src/tracer/TracerFactory.cpp

    src/exporter/JsonExporter.cpp

    src/command/QuitCommand.cpp
    src/command/RefreshCommand.cpp

    src/ui/Dashboard.cpp

    src/controller/TraceController.cpp

    src/cli/CLI.cpp
)

# --------------------------------------------------
# Executable
# --------------------------------------------------

add_executable(
    systrace
    ${SOURCES}
)

# --------------------------------------------------
# Include directory
# --------------------------------------------------

target_include_directories(
    systrace
    PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

# --------------------------------------------------
# Libraries
# --------------------------------------------------

target_link_libraries(
    systrace
    PRIVATE

    ftxui::component
    ftxui::dom
    ftxui::screen

    spdlog::spdlog

    nlohmann_json::nlohmann_json

    pthread
)

# --------------------------------------------------
# Linux
# --------------------------------------------------

if(NOT UNIX OR APPLE)

    message(
        FATAL_ERROR
        "SysTrace requires Linux."
    )

endif()

# --------------------------------------------------
# Compiler warnings
# --------------------------------------------------

target_compile_options(
    systrace
    PRIVATE

    -Wall
    -Wextra
    -Wpedantic
)

# --------------------------------------------------
# Output
# --------------------------------------------------

set_target_properties(
    systrace
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY
    ${CMAKE_BINARY_DIR}
)