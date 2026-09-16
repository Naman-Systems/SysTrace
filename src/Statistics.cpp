#include "Statistics.hpp"
#include "SyscallTable.hpp"
#include <algorithm>

namespace systrace {

void Statistics::start() {
    startTime_ = std::chrono::steady_clock::now();
}

void Statistics::reset() {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        callCounts_.clear();
    }
    totalCalls_.store(0);
    start();
}

void Statistics::record(const SyscallEvent& event) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        ++callCounts_[event.name.empty() ? syscallName(event.number) : event.name];
    }
    ++totalCalls_;
}

void Statistics::onSyscall(const SyscallEvent& event) {
    record(event);
}

void Statistics::recordCall(long syscallNum) {
    record(SyscallEvent{syscallNum, syscallName(syscallNum), std::chrono::steady_clock::now()});
}

double Statistics::runtimeSeconds() const {
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(now - startTime_).count();
}

std::vector<std::pair<std::string, uint64_t>> Statistics::topCalls(size_t n) const {
    std::lock_guard<std::mutex> lock(mutex_);

    std::vector<std::pair<std::string, uint64_t>> sorted(callCounts_.begin(),
                                                          callCounts_.end());
    std::sort(sorted.begin(), sorted.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    if (sorted.size() > n) sorted.resize(n);
    return sorted;
}

TraceSnapshot Statistics::snapshot(pid_t pid, const std::string& processName) const {
    TraceSnapshot snapshot;
    snapshot.pid = pid;
    snapshot.processName = processName;
    snapshot.totalCalls = totalCalls();
    snapshot.runtimeSeconds = runtimeSeconds();

    for (const auto& [name, count] : topCalls(10)) {
        snapshot.topSyscalls.push_back({name, count});
    }

    return snapshot;
}

} // namespace systrace
