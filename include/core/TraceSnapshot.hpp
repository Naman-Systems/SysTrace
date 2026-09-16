#pragma once

#include <cstdint>
#include <string>
#include <sys/types.h>
#include <vector>

namespace systrace {

struct SyscallInfo {
    std::string name;
    uint64_t count = 0;
};

struct TraceSnapshot {
    pid_t pid = -1;
    std::string processName;
    uint64_t totalCalls = 0;
    double runtimeSeconds = 0.0;
    uint64_t cpuUsagePercent = 0;
    uint64_t threadCount = 0;
    pid_t parentPid = -1;
    std::vector<SyscallInfo> topSyscalls;
};

} // namespace systrace