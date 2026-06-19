#pragma once
#include "Monitor.hpp"
#include "Process.hpp"
#include "Statistics.hpp"
#include <memory>
#include <thread>

namespace systrace {

class Tracer : public Monitor {
public:
    Tracer(std::unique_ptr<Process> process, std::shared_ptr<Statistics> stats);
    ~Tracer() override;

    void start() override;
    void stop() override;

    pid_t pid() const { return process_->pid(); }
    const std::string& processName() const { return process_->name(); }

private:
    void traceLoop();

    std::unique_ptr<Process> process_;
    std::shared_ptr<Statistics> stats_;
    std::thread tracerThread_;
};

} // namespace systrace
