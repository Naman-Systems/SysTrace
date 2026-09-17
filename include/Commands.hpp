#pragma once

#include "ICommand.hpp"
#include "IExporter.hpp"
#include "ISnapshotProvider.hpp"
#include <functional>
#include <memory>
#include <string>
#include <sys/types.h>

namespace systrace {

class QuitCommand : public ICommand {
public:
    explicit QuitCommand(std::function<void()> onQuit)
        : onQuit_(std::move(onQuit)) {}

    void execute() override {
        if (onQuit_) {
            onQuit_();
        }
    }

    std::string name() const override { return "Quit"; }

private:
    std::function<void()> onQuit_;
};

class SaveSnapshotCommand : public ICommand {
public:
    SaveSnapshotCommand(std::shared_ptr<const ISnapshotProvider> provider,
                        pid_t pid,
                        std::string processName,
                        std::shared_ptr<IExporter> exporter,
                        std::string outputPath,
                        std::function<void(bool, const std::string&)> onComplete = nullptr);

    void execute() override;
    std::string name() const override { return "Save Snapshot"; }
    bool canExecute() const override;

private:
    std::shared_ptr<const ISnapshotProvider> provider_;
    pid_t pid_;
    std::string processName_;
    std::shared_ptr<IExporter> exporter_;
    std::string outputPath_;
    std::function<void(bool, const std::string&)> onComplete_;
};

} // namespace systrace
