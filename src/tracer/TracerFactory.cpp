#include "tracer/TracerFactory.hpp"

#include "tracer/PtraceTracer.hpp"

namespace systrace {

std::unique_ptr<ITracer> TracerFactory::create(
    std::unique_ptr<Process> process
) {
    return std::make_unique<PtraceTracer>(
        std::move(process)
    );
}

} // namespace systrace