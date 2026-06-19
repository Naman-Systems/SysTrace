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
    src/Tracer.cpp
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
