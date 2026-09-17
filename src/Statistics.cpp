#include "Statistics.hpp"
#include "SyscallTable.hpp"
#include <algorithm>

namespace systrace {

Statistics::Statistics()
    : startTime_(std::chrono::steady_clock::now()) {}

void Statistics::start() {
    std::lock_guard<std::mutex> lock(mutex_);
    startTime_ = std::chrono::steady_clock::now();
}

void Statistics::reset() {
    std::lock_guard<std::mutex> lock(mutex_);
    callCounts_.clear();
    totalCalls_.store(0, std::memory_order_relaxed);
    startTime_ = std::chrono::steady_clock::now();
}

void Statistics::record(const SyscallEvent& event) {
    const std::string& name = event.name.empty() ? syscallName(event.number) : event.name;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        ++callCounts_[name];
    }
    totalCalls_.fetch_add(1, std::memory_order_relaxed);
}

void Statistics::onSyscall(const SyscallEvent& event) {
    record(event);
}

void Statistics::recordCall(long syscallNum) {
    record(SyscallEvent{syscallNum, syscallName(syscallNum), std::chrono::steady_clock::now()});
}

double Statistics::runtimeSeconds() const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(now - startTime_).count();
}

std::vector<std::pair<std::string, uint64_t>> Statistics::topCalls(size_t n) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::pair<std::string, uint64_t>> sorted(callCounts_.begin(), callCounts_.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    if (n < sorted.size()) {
        sorted.resize(n);
    }
    return sorted;
}

TraceSnapshot Statistics::snapshot(pid_t pid, const std::string& processName) const {
    std::lock_guard<std::mutex> lock(mutex_);
    TraceSnapshot snap;
    snap.pid = pid;
    snap.processName = processName;
    snap.totalCalls = totalCalls_.load(std::memory_order_relaxed);
    auto now = std::chrono::steady_clock::now();
    snap.runtimeSeconds = std::chrono::duration<double>(now - startTime_).count();

    std::vector<std::pair<std::string, uint64_t>> sorted(callCounts_.begin(), callCounts_.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    size_t limit = std::min<size_t>(10, sorted.size());
    snap.topSyscalls.reserve(limit);
    for (size_t i = 0; i < limit; ++i) {
        snap.topSyscalls.push_back({sorted[i].first, sorted[i].second});
    }

    return snap;
}

} // namespace systrace
