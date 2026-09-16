#include "Tracer.hpp"
#include "core/SyscallEvent.hpp"
#include "SyscallTable.hpp"
#include <cerrno>
#include <cstring>
#include <chrono>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <spdlog/spdlog.h>

namespace systrace {

Tracer::Tracer(std::unique_ptr<Process> process, std::shared_ptr<TraceEventBus> eventBus)
    : process_(std::move(process)), eventBus_(std::move(eventBus)) {}

Tracer::~Tracer() {
    stop();
}

void Tracer::start() {
    running_ = true;
    tracerThread_ = std::thread([this] { traceLoop(); });
}

void Tracer::stop() {
    running_ = false;
    if (tracerThread_.joinable()) {
        tracerThread_.join();
    }
}

void Tracer::traceLoop() {
    const pid_t pid = process_->pid();
    int status = 0;

    if (!process_->isSpawned()) {
        if (ptrace(PTRACE_ATTACH, pid, nullptr, nullptr) < 0) {
            spdlog::error("PTRACE_ATTACH failed for PID {}: {}", pid, strerror(errno));
            running_ = false;
            return;
        }
    }

    if (waitpid(pid, &status, 0) < 0) {
        spdlog::error("Initial waitpid failed: {}", strerror(errno));
        running_ = false;
        return;
    }

    ptrace(PTRACE_SETOPTIONS, pid, 0,
           reinterpret_cast<void*>(static_cast<uintptr_t>(PTRACE_O_TRACESYSGOOD)));

    bool in_syscall = false;

    while (running_) {
        if (ptrace(PTRACE_SYSCALL, pid, nullptr, nullptr) < 0) break;

        if (waitpid(pid, &status, 0) < 0) break;

        if (WIFEXITED(status) || WIFSIGNALED(status)) {
            running_ = false;
            break;
        }

        if (!WIFSTOPPED(status)) continue;

        if (WSTOPSIG(status) == (SIGTRAP | 0x80)) {
            if (!in_syscall) {
                struct user_regs_struct regs{};
                if (ptrace(PTRACE_GETREGS, pid, nullptr, &regs) == 0) {
                    SyscallEvent event;
                    event.number = static_cast<long>(regs.orig_rax);
                    event.name = syscallName(event.number);
                    event.timestamp = std::chrono::steady_clock::now();
                    eventBus_->publish(event);
                }
                in_syscall = true;
            } else {
                in_syscall = false;
            }
        }
    }

    ptrace(PTRACE_DETACH, pid, nullptr, nullptr);
    running_ = false;
}

} // namespace systrace
