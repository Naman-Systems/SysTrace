#include "tracer/PtraceTracer.hpp"

#include "syscall/SyscallTable.hpp"

#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <signal.h>
#include <unistd.h>

namespace systrace {

PtraceTracer::PtraceTracer(
    std::unique_ptr<Process> process
)
    : process_(std::move(process)) {
}

PtraceTracer::~PtraceTracer() {
    stop();
}

void PtraceTracer::addObserver(ITraceObserver* observer) {
    eventBus_.subscribe(observer);
}

void PtraceTracer::start() {

    if (running_) {
        return;
    }

    stopRequested_ = false;
    running_ = true;

    tracingThread_ = std::thread(
        &PtraceTracer::traceLoop,
        this
    );
}

void PtraceTracer::stop() {

    if (!running_) {
        return;
    }

    stopRequested_ = true;

    if (process_ && process_->isAttached()) {

        /*
         * Interrupt waitpid/ptrace execution.
         * SIGSTOP is used so the tracing thread can
         * leave its blocking wait.
         */
        kill(
            process_->pid(),
            SIGSTOP
        );
    }

    if (tracingThread_.joinable()) {
        tracingThread_.join();
    }

    if (process_) {
        process_->detach();
    }

    running_ = false;
}

bool PtraceTracer::isRunning() const {
    return running_;
}

void PtraceTracer::traceLoop() {

    if (!process_ || !process_->isAttached()) {
        running_ = false;
        return;
    }

    ptrace(
        PTRACE_SYSCALL,
        process_->pid(),
        nullptr,
        nullptr
    );

    while (!stopRequested_) {

        int status{};

        const pid_t result =
            waitpid(
                process_->pid(),
                &status,
                0
            );

        if (result == -1) {
            break;
        }

        if (WIFEXITED(status) ||
            WIFSIGNALED(status)) {
            break;
        }

        if (!WIFSTOPPED(status)) {
            continue;
        }

        if (stopRequested_) {
            break;
        }

        const int signal = WSTOPSIG(status);

        if (signal == (SIGTRAP | 0x80)) {

            traceSyscall();
        }

        ptrace(
            PTRACE_SYSCALL,
            process_->pid(),
            nullptr,
            nullptr
        );
    }

    running_ = false;
}

void PtraceTracer::traceSyscall() {

    struct user_regs_struct registers {};

    if (ptrace(
            PTRACE_GETREGS,
            process_->pid(),
            nullptr,
            &registers
        ) == -1) {
        return;
    }

    const long syscallNumber =
        static_cast<long>(registers.orig_rax);

    SyscallEvent event;

    event.syscall_number = syscallNumber;

    event.syscall_name =
        SyscallTable::resolve(syscallNumber);

    eventBus_.publish(event);
}

} // namespace systrace