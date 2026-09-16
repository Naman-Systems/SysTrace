#pragma once

#include "ITraceObserver.hpp"
#include <mutex>
#include <vector>

namespace systrace {

class TraceEventBus {
public:
    void addObserver(ITraceObserver& observer);
    void publish(const SyscallEvent& event);

private:
    std::mutex mutex_;
    std::vector<ITraceObserver*> observers_;
};

} // namespace systrace