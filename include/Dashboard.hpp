#pragma once

#include "ICommand.hpp"
#include "ISnapshotProvider.hpp"
#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <sys/types.h>

namespace systrace {

class Dashboard {
public:
    Dashboard(std::shared_ptr<const ISnapshotProvider> snapshotProvider,
              pid_t pid,
              std::string processName,
              std::shared_ptr<ICommand> quitCmd,
              std::shared_ptr<ICommand> saveCmd = nullptr);
    ~Dashboard() = default;

    Dashboard(const Dashboard&) = delete;
    Dashboard& operator=(const Dashboard&) = delete;

    void run();
    void stop();
    void setStatusMessage(std::string message);

private:
    std::shared_ptr<const ISnapshotProvider> snapshotProvider_;
    pid_t pid_;
    std::string processName_;
    std::shared_ptr<ICommand> quitCmd_;
    std::shared_ptr<ICommand> saveCmd_;
    std::atomic<bool> running_{false};
    mutable std::mutex statusMutex_;
    std::string statusMessage_;
};

} // namespace systrace
