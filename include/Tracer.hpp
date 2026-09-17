#pragma once

#include "ITracer.hpp"
#include "Monitor.hpp"
#include "Process.hpp"
#include "TraceEventBus.hpp"
#include <memory>
#include <thread>

namespace systrace {

class Tracer : public Monitor, public ITracer {
public:
    Tracer(std::unique_ptr<Process> process, std::shared_ptr<TraceEventBus> eventBus);
    ~Tracer() override;

    Tracer(const Tracer&) = delete;
    Tracer& operator=(const Tracer&) = delete;

    void start() override;
    void stop() override;
    bool isRunning() const override { return Monitor::isRunning(); }

    pid_t pid() const override { return process_ ? process_->pid() : -1; }
    const std::string& processName() const override;

private:
    void traceLoop();

    std::unique_ptr<Process> process_;
    std::shared_ptr<TraceEventBus> eventBus_;
    std::thread tracerThread_;
};

} // namespace systrace
