#pragma once
#include <atomic>
#include <chrono>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace systrace {

class Statistics {
public:
    void start();
    void recordCall(long syscallNum);

    uint64_t totalCalls() const { return totalCalls_.load(); }
    double runtimeSeconds() const;
    std::vector<std::pair<std::string, uint64_t>> topCalls(size_t n) const;

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, uint64_t> callCounts_;
    std::atomic<uint64_t> totalCalls_{0};
    std::chrono::steady_clock::time_point startTime_;
};

} // namespace systrace
