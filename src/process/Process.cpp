#include "Process.hpp"
#include <cerrno>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <sys/ptrace.h>
#include <unistd.h>

namespace systrace {

Process::Process(pid_t pid)
    : pid_(pid), name_(resolveName(pid)), spawned_(false) {}

Process::Process(pid_t pid, std::string name, bool spawned)
    : pid_(pid), name_(std::move(name)), spawned_(spawned) {}

std::unique_ptr<Process> Process::spawn(const std::string& path,
                                         const std::vector<std::string>& args) {
    pid_t pid = fork();
    if (pid < 0) {
        throw std::runtime_error(std::string("fork() failed: ") + strerror(errno));
    }

    if (pid == 0) {
        ptrace(PTRACE_TRACEME, 0, nullptr, nullptr);

        std::vector<char*> argv;
        argv.push_back(const_cast<char*>(path.c_str()));
        for (const auto& arg : args) {
            argv.push_back(const_cast<char*>(arg.c_str()));
        }
        argv.push_back(nullptr);

        execvp(path.c_str(), argv.data());
        _exit(127);
    }

    std::string name = std::filesystem::path(path).filename().string();
    return std::unique_ptr<Process>(new Process(pid, std::move(name), true));
}

std::string Process::resolveName(pid_t pid) {
    std::ifstream f("/proc/" + std::to_string(pid) + "/comm");
    std::string name;
    if (std::getline(f, name)) return name;
    return "unknown";
}

} // namespace systrace
