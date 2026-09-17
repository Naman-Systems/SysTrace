#pragma once

#include <sys/types.h>

#include <string>
#include <vector>

namespace systrace {

class Process {
public:
    explicit Process(pid_t pid);

    Process(const Process&) = delete;
    Process& operator=(const Process&) = delete;

    pid_t pid() const;

    const std::string& name() const;

    bool attach();

    bool spawn(const std::vector<std::string>& arguments);

    void detach();

    bool isAttached() const;

private:
    pid_t pid_;
    std::string name_;
    bool attached_{false};

    bool readProcessName();
};

} // namespace systrace