#include "process/Process.hpp"

#include <sys/ptrace.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <fstream>

namespace systrace {

Process::Process(pid_t pid)
    : pid_(pid) {
    readProcessName();
}

pid_t Process::pid() const {
    return pid_;
}

const std::string& Process::name() const {
    return name_;
}

bool Process::readProcessName() {
    const std::string path =
        "/proc/" + std::to_string(pid_) + "/comm";

    std::ifstream file(path);

    if (!file) {
        return false;
    }

    std::getline(file, name_);

    return true;
}

bool Process::attach() {
    if (ptrace(PTRACE_ATTACH, pid_, nullptr, nullptr) == -1) {
        return false;
    }

    int status{};

    if (waitpid(pid_, &status, 0) == -1) {
        return false;
    }

    attached_ = true;

    readProcessName();

    return true;
}

bool Process::spawn(const std::vector<std::string>& arguments) {
    if (arguments.empty()) {
        return false;
    }

    pid_t child = fork();

    if (child == -1) {
        return false;
    }

    if (child == 0) {
        if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) == -1) {
            _exit(1);
        }

        raise(SIGSTOP);

        std::vector<char*> argv;

        for (const auto& argument : arguments) {
            argv.push_back(const_cast<char*>(argument.c_str()));
        }

        argv.push_back(nullptr);

        execvp(argv[0], argv.data());

        _exit(127);
    }

    pid_ = child;

    int status{};

    if (waitpid(child, &status, 0) == -1) {
        return false;
    }

    if (!WIFSTOPPED(status)) {
        return false;
    }

    ptrace(
        PTRACE_SETOPTIONS,
        child,
        nullptr,
        PTRACE_O_TRACESYSGOOD
    );

    attached_ = true;

    readProcessName();

    return true;
}

void Process::detach() {
    if (!attached_) {
        return;
    }

    ptrace(
        PTRACE_DETACH,
        pid_,
        nullptr,
        nullptr
    );

    attached_ = false;
}

bool Process::isAttached() const {
    return attached_;
}

} // namespace systrace