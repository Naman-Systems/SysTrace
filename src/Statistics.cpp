#include "Statistics.hpp"
#include "SyscallTable.hpp"
#include <algorithm>

namespace systrace {

void Statistics::start() {
    startTime_ = std::chrono::steady_clock::now();
}

void Statistics::recordCall(long syscallNum) {
    const std::string& name = syscallName(syscallNum);
    {
        std::lock_guard<std::mutex> lock(mutex_);
        ++callCounts_[name];
    }
    ++totalCalls_;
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

} // namespace systrace
