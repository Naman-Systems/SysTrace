#pragma once

#include "ITracer.hpp"
#include "Process.hpp"
#include "TraceEventBus.hpp"
#include <memory>

namespace systrace {

class TracerFactory {
public:
    static std::unique_ptr<ITracer> create(std::unique_ptr<Process> process,
                                           std::shared_ptr<TraceEventBus> eventBus);
};

} // namespace systrace