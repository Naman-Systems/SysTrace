#pragma once

#include "core/ITracer.hpp"
#include "core/Types.hpp"

#include <atomic>
#include <functional>

namespace systrace {

class Dashboard {
public:
    Dashboard(
        std::function<TraceSnapshot()> snapshotProvider,
        std::function<void()> stopCallback
    );

    void run();

private:
    std::function<TraceSnapshot()> snapshotProvider_;
    std::function<void()> stopCallback_;

    std::atomic<bool> running_{true};

    void renderSnapshot(
        const TraceSnapshot& snapshot
    );
};

} // namespace systrace