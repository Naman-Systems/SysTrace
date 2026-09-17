#pragma once

#include "core/ITracer.hpp"
#include "observer/TraceEventBus.hpp"
#include "process/Process.hpp"

#include <atomic>
#include <memory>
#include <thread>
#include <vector>

namespace systrace {

class PtraceTracer final : public ITracer {
public:
    explicit PtraceTracer(std::unique_ptr<Process> process);

    ~PtraceTracer() override;

    void addObserver(ITraceObserver* observer) override;

    void start() override;

    void stop() override;

    bool isRunning() const override;

private:
    std::unique_ptr<Process> process_;

    TraceEventBus eventBus_;

    std::thread tracingThread_;

    std::atomic<bool> running_{false};
    std::atomic<bool> stopRequested_{false};

    void traceLoop();

    void traceSyscall();

    bool handleStop(int status);
};

} // namespace systrace