#pragma once

#include <chrono>
#include <string>

namespace systrace {

struct SyscallEvent {
    long number = -1;
    std::string name;
    std::chrono::steady_clock::time_point timestamp{};
};

} // namespace systrace