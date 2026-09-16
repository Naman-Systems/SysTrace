#pragma once

#include "ITracer.hpp"
#include <utility>

namespace systrace {

class MockTracer : public ITracer {
public:
    void start() override { running_ = true; }
    void stop() override { running_ = false; }
    bool isRunning() const override { return running_; }
    int pid() const override { return pid_; }
    const std::string& processName() const override { return processName_; }

    void setPid(int pid) { pid_ = pid; }
    void setProcessName(std::string processName) { processName_ = std::move(processName); }

private:
    bool running_ = false;
    int pid_ = -1;
    std::string processName_;
};

} // namespace systrace