#pragma once

#include "CLI.hpp"
#include "IExporter.hpp"
#include "ISnapshotProvider.hpp"
#include "ITracer.hpp"
#include "TraceEventBus.hpp"
#include <memory>

namespace systrace {

class SysTraceController {
public:
    SysTraceController(Config config,
                       std::unique_ptr<ITracer> tracer,
                       std::shared_ptr<ISnapshotProvider> snapshotProvider,
                       std::shared_ptr<TraceEventBus> eventBus,
                       std::shared_ptr<IExporter> exporter);
    ~SysTraceController() = default;

    SysTraceController(const SysTraceController&) = delete;
    SysTraceController& operator=(const SysTraceController&) = delete;

    int run();

private:
    Config config_;
    std::unique_ptr<ITracer> tracer_;
    std::shared_ptr<ISnapshotProvider> snapshotProvider_;
    std::shared_ptr<TraceEventBus> eventBus_;
    std::shared_ptr<IExporter> exporter_;
};

} // namespace systrace
