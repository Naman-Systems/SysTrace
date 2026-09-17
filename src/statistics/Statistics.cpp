#include "statistics/Statistics.hpp"

#include <algorithm>

namespace systrace {

Statistics::Statistics(
    pid_t pid,
    std::string processName
)
    : pid_(pid),
      processName_(std::move(processName)) {
}

void Statistics::startTimer() {
    std::lock_guard<std::mutex> lock(mutex_);

    startTime_ = std::chrono::steady_clock::now();
    timerStarted_ = true;
    timerStopped_ = false;
}

void Statistics::stopTimer() {
    std::lock_guard<std::mutex> lock(mutex_);

    endTime_ = std::chrono::steady_clock::now();
    timerStopped_ = true;
}

void Statistics::onSyscall(const SyscallEvent& event) {

    std::lock_guard<std::mutex> lock(mutex_);

    ++counters_[event.syscall_name];
    ++totalCalls_;
}

TraceSnapshot Statistics::snapshot() const {

    std::lock_guard<std::mutex> lock(mutex_);

    TraceSnapshot snapshot;

    snapshot.pid = pid_;
    snapshot.process_name = processName_;
    snapshot.total_calls = totalCalls_;

    if (timerStarted_) {

        const auto end =
            timerStopped_
                ? endTime_
                : std::chrono::steady_clock::now();

        snapshot.runtime_seconds =
            std::chrono::duration<double>(
                end - startTime_
            ).count();
    }

    for (const auto& [name, count] : counters_) {
        snapshot.syscalls.push_back({
            name,
            count
        });
    }

    std::sort(
        snapshot.syscalls.begin(),
        snapshot.syscalls.end(),
        [](const SyscallStat& a, const SyscallStat& b) {
            return a.count > b.count;
        }
    );

    return snapshot;
}

} // namespace systrace