#pragma once

#include "core/ITraceObserver.hpp"

namespace systrace {

class ITracer {
public:
    virtual ~ITracer() = default;

    virtual void addObserver(ITraceObserver* observer) = 0;

    virtual void start() = 0;

    virtual void stop() = 0;

    virtual bool isRunning() const = 0;
};

} // namespace systrace