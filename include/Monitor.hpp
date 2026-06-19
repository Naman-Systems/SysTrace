#pragma once
#include <atomic>

namespace systrace {

class Monitor {
public:
    virtual ~Monitor() = default;
    virtual void start() = 0;
    virtual void stop() = 0;
    bool isRunning() const { return running_.load(); }

protected:
    std::atomic<bool> running_{false};
};

} // namespace systrace
