#pragma once

#include "ITracer.hpp"
#include "TraceEventBus.hpp"
#include <chrono>
#include <memory>
#include <string>
#include <utility>

namespace systrace {

class MockTracer final : public ITracer {
public:
    explicit MockTracer(pid_t pid = 1234,
                        std::string processName = "mock_proc",
                        std::shared_ptr<TraceEventBus> eventBus = nullptr)
        : pid_(pid)
        , processName_(std::move(processName))
        , eventBus_(std::move(eventBus)) {}

    void start() override { running_ = true; }
    void stop() override { running_ = false; }
    bool isRunning() const override { return running_; }
    pid_t pid() const override { return pid_; }
    const std::string& processName() const override { return processName_; }

    void emitSyscall(long number, const std::string& name = "") {
        if (eventBus_) {
            SyscallEvent event;
            event.number = number;
            event.name = name;
            event.timestamp = std::chrono::steady_clock::now();
            eventBus_->publish(event);
        }
    }

private:
    pid_t pid_ = -1;
    std::string processName_;
    std::shared_ptr<TraceEventBus> eventBus_;
    bool running_ = false;
};

} // namespace systrace