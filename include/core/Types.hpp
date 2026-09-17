#pragma once

#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

namespace systrace {

struct SyscallEvent {
    long syscall_number{};
    std::string syscall_name;
};

struct SyscallStat {
    std::string name;
    std::uint64_t count{};
};

struct TraceSnapshot {
    pid_t pid{};
    std::string process_name;

    std::uint64_t total_calls{};
    double runtime_seconds{};

    std::vector<SyscallStat> syscalls;
};

} // namespace systrace