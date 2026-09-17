#include "observer/TraceEventBus.hpp"

#include <algorithm>

namespace systrace {

void TraceEventBus::subscribe(ITraceObserver* observer) {
    if (!observer) {
        return;
    }

    std::lock_guard<std::mutex> lock(mutex_);

    if (std::find(
            observers_.begin(),
            observers_.end(),
            observer
        ) == observers_.end()) {
        observers_.push_back(observer);
    }
}

void TraceEventBus::publish(const SyscallEvent& event) {
    std::vector<ITraceObserver*> targets;

    {
        std::lock_guard<std::mutex> lock(mutex_);
        targets = observers_;
    }

    for (auto* observer : targets) {
        if (observer) {
            observer->onSyscall(event);
        }
    }
}

} // namespace systrace