#pragma once
#include <memory>
#include <string>
#include <vector>
#include <sys/types.h>

namespace systrace {

class Process {
public:
    explicit Process(pid_t pid);

    static std::unique_ptr<Process> spawn(const std::string& path,
                                           const std::vector<std::string>& args);

    pid_t pid() const { return pid_; }
    const std::string& name() const { return name_; }
    bool isSpawned() const { return spawned_; }

private:
    Process(pid_t pid, std::string name, bool spawned);

    static std::string resolveName(pid_t pid);

    pid_t pid_;
    std::string name_;
    bool spawned_;
};

} // namespace systrace
