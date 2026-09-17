#pragma once

#include <string>
#include <sys/types.h>

namespace systrace {

class ITracer {
public:
    virtual ~ITracer() = default;

    virtual void start() = 0;
    virtual void stop() = 0;
    virtual bool isRunning() const = 0;
    virtual pid_t pid() const = 0;
    virtual const std::string& processName() const = 0;
};

} // namespace systrace