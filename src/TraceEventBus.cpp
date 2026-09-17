#include "TraceEventBus.hpp"
#include <algorithm>

namespace systrace {

void TraceEventBus::addObserver(ITraceObserver& observer) {
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.push_back(&observer);
}

void TraceEventBus::removeObserver(ITraceObserver& observer) {
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.erase(std::remove(observers_.begin(), observers_.end(), &observer),
                     observers_.end());
}

void TraceEventBus::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.clear();
}

size_t TraceEventBus::observerCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return observers_.size();
}

void TraceEventBus::publish(const SyscallEvent& event) {
    std::vector<ITraceObserver*> targets;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        targets = observers_;
    }

    for (auto* obs : targets) {
        if (obs) {
            obs->onSyscall(event);
        }
    }
}

} // namespace systrace