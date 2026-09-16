#include "TracerFactory.hpp"
#include "Tracer.hpp"

namespace systrace {

std::unique_ptr<ITracer> TracerFactory::create(std::unique_ptr<Process> process,
                                               std::shared_ptr<TraceEventBus> eventBus) {
    return std::make_unique<Tracer>(std::move(process), std::move(eventBus));
}

} // namespace systrace