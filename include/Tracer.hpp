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

    void start() override;
    void stop() override;
    bool isRunning() const override { return Monitor::isRunning(); }

    int pid() const override { return process_->pid(); }
    const std::string& processName() const override { return process_->name(); }

private:
    void traceLoop();

    std::unique_ptr<Process> process_;
    std::shared_ptr<TraceEventBus> eventBus_;
    std::thread tracerThread_;
};

} // namespace systrace
