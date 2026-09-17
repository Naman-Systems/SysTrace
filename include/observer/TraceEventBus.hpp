#pragma once

#include "ITraceObserver.hpp"
#include <cstddef>
#include <mutex>
#include <vector>

namespace systrace {

class TraceEventBus {
public:
    TraceEventBus() = default;
    ~TraceEventBus() = default;

    TraceEventBus(const TraceEventBus&) = delete;
    TraceEventBus& operator=(const TraceEventBus&) = delete;

    void addObserver(ITraceObserver& observer);
    void removeObserver(ITraceObserver& observer);
    void clear();
    void publish(const SyscallEvent& event);
    size_t observerCount() const;

private:
    mutable std::mutex mutex_;
    std::vector<ITraceObserver*> observers_;
};

} // namespace systrace