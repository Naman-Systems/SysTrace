#include "TraceEventBus.hpp"

namespace systrace {

void TraceEventBus::addObserver(ITraceObserver& observer) {
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.push_back(&observer);
}

void TraceEventBus::publish(const SyscallEvent& event) {
    std::vector<ITraceObserver*> observers;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        observers = observers_;
    }

    for (auto* observer : observers) {
        if (observer) {
            observer->onSyscall(event);
        }
    }
}

} // namespace systrace