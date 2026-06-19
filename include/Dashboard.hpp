#pragma once
#include "Statistics.hpp"
#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <sys/types.h>

namespace systrace {

class Dashboard {
public:
    Dashboard(std::shared_ptr<Statistics> stats,
              pid_t pid,
              std::string processName,
              std::function<void()> stopCallback);

    void run();
    void stop();

private:
    std::shared_ptr<Statistics> stats_;
    pid_t pid_;
    std::string processName_;
    std::function<void()> stopCallback_;
    std::atomic<bool> running_{false};
};

} // namespace systrace
