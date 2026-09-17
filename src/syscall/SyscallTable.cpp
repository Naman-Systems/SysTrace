#include "syscall/SyscallTable.hpp"

#include <unordered_map>

namespace systrace {

std::string SyscallTable::resolve(long number) {

    static const std::unordered_map<long, std::string> table = {

        {0, "read"},
        {1, "write"},
        {2, "open"},
        {3, "close"},
        {4, "stat"},
        {5, "fstat"},
        {6, "lstat"},
        {7, "poll"},
        {8, "lseek"},
        {9, "mmap"},
        {10, "mprotect"},
        {11, "munmap"},
        {12, "brk"},
        {13, "rt_sigaction"},
        {14, "rt_sigprocmask"},
        {16, "ioctl"},
        {17, "pread64"},
        {18, "pwrite64"},
        {19, "readv"},
        {20, "writev"},
        {21, "access"},
        {22, "pipe"},
        {24, "sched_yield"},
        {32, "dup"},
        {33, "dup2"},
        {35, "nanosleep"},
        {39, "getpid"},
        {41, "socket"},
        {42, "connect"},
        {43, "accept"},
        {44, "sendto"},
        {45, "recvfrom"},
        {46, "sendmsg"},
        {47, "recvmsg"},
        {48, "shutdown"},
        {49, "bind"},
        {50, "listen"},
        {51, "getsockname"},
        {52, "getpeername"},
        {53, "socketpair"},
        {54, "setsockopt"},
        {55, "getsockopt"},
        {56, "clone"},
        {57, "fork"},
        {58, "vfork"},
        {59, "execve"},
        {60, "exit"},
        {61, "wait4"},
        {62, "kill"},
        {63, "uname"},
        {72, "fcntl"},
        {73, "flock"},
        {74, "fsync"},
        {75, "fdatasync"},
        {76, "truncate"},
        {77, "ftruncate"},
        {78, "getdents"},
        {79, "getcwd"},
        {80, "chdir"},
        {81, "fchdir"},
        {82, "rename"},
        {83, "mkdir"},
        {84, "rmdir"},
        {85, "creat"},
        {86, "link"},
        {87, "unlink"},
        {89, "readlink"},
        {90, "chmod"},
        {91, "fchmod"},
        {92, "chown"},
        {93, "fchown"},
        {94, "lchown"},
        {95, "umask"},
        {96, "gettimeofday"},
        {97, "getrlimit"},
        {98, "getrusage"},
        {99, "sysinfo"},
        {102, "getuid"},
        {104, "getgid"},
        {107, "geteuid"},
        {108, "getegid"},
        {110, "getppid"},
        {158, "arch_prctl"},
        {202, "futex"},
        {217, "getdents64"},
        {228, "clock_gettime"},
        {231, "exit_group"},
        {257, "openat"},
        {262, "newfstatat"},
        {273, "set_robust_list"},
        {302, "prlimit64"},
        {318, "getrandom"},
        {321, "bpf"},
        {322, "execveat"},
        {332, "statx"}
    };

    auto it = table.find(number);

    if (it != table.end()) {
        return it->second;
    }

    return "syscall_" + std::to_string(number);
}

} // namespace systrace