#pragma once
#include "ITraceObserver.hpp"
#include "core/SyscallEvent.hpp"
#include "core/TraceSnapshot.hpp"
#include <atomic>
#include <chrono>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace systrace {

class Statistics : public ITraceObserver {
public:
    void start();
    void reset();
    void record(const SyscallEvent& event);
    void recordCall(long syscallNum);
    void onSyscall(const SyscallEvent& event) override;

    uint64_t totalCalls() const { return totalCalls_.load(); }
    double runtimeSeconds() const;
    std::vector<std::pair<std::string, uint64_t>> topCalls(size_t n) const;
    TraceSnapshot snapshot(pid_t pid = -1, const std::string& processName = {}) const;

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, uint64_t> callCounts_;
    std::atomic<uint64_t> totalCalls_{0};
    std::chrono::steady_clock::time_point startTime_;
};

} // namespace systrace
