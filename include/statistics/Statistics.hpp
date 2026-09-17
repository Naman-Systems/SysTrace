#pragma once

#include "core/ITraceObserver.hpp"
#include "core/Types.hpp"

#include <chrono>
#include <map>
#include <mutex>
#include <string>

namespace systrace {

class Statistics final : public ITraceObserver {
public:
    Statistics(pid_t pid, std::string processName);

    void onSyscall(const SyscallEvent& event) override;

    TraceSnapshot snapshot() const;

    void startTimer();

    void stopTimer();

private:
    pid_t pid_;
    std::string processName_;

    mutable std::mutex mutex_;

    std::map<std::string, std::uint64_t> counters_;

    std::uint64_t totalCalls_{0};

    std::chrono::steady_clock::time_point startTime_;
    std::chrono::steady_clock::time_point endTime_;

    bool timerStarted_{false};
    bool timerStopped_{false};
};

} // namespace systrace