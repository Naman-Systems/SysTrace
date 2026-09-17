#include "Commands.hpp"
#include <filesystem>
#include <spdlog/spdlog.h>

namespace systrace {

SaveSnapshotCommand::SaveSnapshotCommand(std::shared_ptr<const ISnapshotProvider> provider,
                                         pid_t pid,
                                         std::string processName,
                                         std::shared_ptr<IExporter> exporter,
                                         std::string outputPath,
                                         std::function<void(bool, const std::string&)> onComplete)
    : provider_(std::move(provider))
    , pid_(pid)
    , processName_(std::move(processName))
    , exporter_(std::move(exporter))
    , outputPath_(std::move(outputPath))
    , onComplete_(std::move(onComplete)) {}

bool SaveSnapshotCommand::canExecute() const {
    return provider_ != nullptr && exporter_ != nullptr && !outputPath_.empty();
}

void SaveSnapshotCommand::execute() {
    if (!canExecute()) {
        spdlog::warn("SaveSnapshotCommand: cannot execute (missing provider, exporter, or empty output path)");
        if (onComplete_) {
            onComplete_(false, "Invalid configuration");
        }
        return;
    }

    try {
        auto parent = std::filesystem::path(outputPath_).parent_path();
        if (!parent.empty()) {
            std::filesystem::create_directories(parent);
        }

        TraceSnapshot snapshot = provider_->snapshot(pid_, processName_);
        bool ok = exporter_->exportData(snapshot, outputPath_);
        if (ok) {
            spdlog::info("Trace snapshot successfully saved to {}", outputPath_);
            if (onComplete_) {
                onComplete_(true, outputPath_);
            }
        } else {
            spdlog::error("Failed to save trace snapshot to {}", outputPath_);
            if (onComplete_) {
                onComplete_(false, "Failed to write file");
            }
        }
    } catch (const std::exception& e) {
        spdlog::error("Exception in SaveSnapshotCommand: {}", e.what());
        if (onComplete_) {
            onComplete_(false, e.what());
        }
    }
}

} // namespace systrace
