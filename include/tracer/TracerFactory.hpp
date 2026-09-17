#pragma once

#include "core/ITracer.hpp"
#include "process/Process.hpp"

#include <memory>

namespace systrace {

class TracerFactory {
public:
    static std::unique_ptr<ITracer> create(
        std::unique_ptr<Process> process
    );
};

} // namespace systrace