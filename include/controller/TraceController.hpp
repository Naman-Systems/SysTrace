#pragma once

#include "core/IExporter.hpp"
#include "core/ITracer.hpp"
#include "statistics/Statistics.hpp"

#include <memory>
#include <string>
#include <vector>

namespace systrace {

class TraceController {
public:
    TraceController(
        std::unique_ptr<ITracer> tracer,
        std::unique_ptr<Statistics> statistics,
        std::unique_ptr<IExporter> exporter
    );

    void run();

    void stop();

    TraceSnapshot snapshot() const;

private:
    std::unique_ptr<ITracer> tracer_;
    std::unique_ptr<Statistics> statistics_;
    std::unique_ptr<IExporter> exporter_;

    bool stopped_{false};
};

} // namespace systrace