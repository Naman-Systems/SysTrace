#include "SysTraceController.hpp"
#include "Commands.hpp"
#include "Dashboard.hpp"
#include <filesystem>
#include <iostream>
#include <spdlog/spdlog.h>

namespace systrace {

SysTraceController::SysTraceController(Config config,
                                       std::unique_ptr<ITracer> tracer,
                                       std::shared_ptr<ISnapshotProvider> snapshotProvider,
                                       std::shared_ptr<TraceEventBus> eventBus,
                                       std::shared_ptr<IExporter> exporter)
    : config_(std::move(config))
    , tracer_(std::move(tracer))
    , snapshotProvider_(std::move(snapshotProvider))
    , eventBus_(std::move(eventBus))
    , exporter_(std::move(exporter)) {}

int SysTraceController::run() {
    if (!tracer_) {
        spdlog::error("SysTraceController: tracer is null");
        return 1;
    }

    const pid_t traced_pid = tracer_->pid();
    const std::string traced_name = tracer_->processName();

    std::string savePath = config_.outputFile.empty() ? "output/trace_snapshot.json" : config_.outputFile;

    auto parent = std::filesystem::path(savePath).parent_path();
    if (!parent.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(parent, ec);
    }

    auto quitCmd = std::make_shared<QuitCommand>([this] {
        if (tracer_) {
            tracer_->stop();
        }
    });

    std::shared_ptr<Dashboard> dashboard;

    auto saveCmd = std::make_shared<SaveSnapshotCommand>(
        snapshotProvider_,
        traced_pid,
        traced_name,
        exporter_,
        savePath,
        [&dashboard](bool success, const std::string& pathOrErr) {
            if (dashboard) {
                if (success) {
                    dashboard->setStatusMessage("Saved JSON to " + pathOrErr);
                } else {
                    dashboard->setStatusMessage("Save failed: " + pathOrErr);
                }
            }
        }
    );

    dashboard = std::make_shared<Dashboard>(
        snapshotProvider_,
        traced_pid,
        traced_name,
        quitCmd,
        saveCmd
    );

    spdlog::info("Starting tracer for PID {} ({})", traced_pid, traced_name);
    tracer_->start();

    spdlog::info("Running dashboard event loop");
    dashboard->run();

    spdlog::info("Stopping tracer");
    tracer_->stop();

    if (!config_.outputFile.empty() && exporter_ && snapshotProvider_) {
        try {
            TraceSnapshot snapshot = snapshotProvider_->snapshot(traced_pid, traced_name);
            if (exporter_->exportData(snapshot, config_.outputFile)) {
                std::cout << "Report saved to: " << config_.outputFile << '\n';
            } else {
                std::cerr << "Export failed to: " << config_.outputFile << '\n';
            }
        } catch (const std::exception& e) {
            std::cerr << "Export failed: " << e.what() << '\n';
        }
    }

    return 0;
}

} // namespace systrace
