#pragma once

#include "core/ITraceObserver.hpp"

#include <mutex>
#include <vector>

namespace systrace {

class TraceEventBus {
public:
    void subscribe(ITraceObserver* observer);

    void publish(const SyscallEvent& event);

private:
    std::vector<ITraceObserver*> observers_;

    mutable std::mutex mutex_;
};

} // namespace systrace