#include "SyscallTable.hpp"
#include <unordered_map>

namespace systrace {

namespace {

const std::unordered_map<long, std::string> kTable = {
    {0,   "read"},            {1,   "write"},          {2,   "open"},
    {3,   "close"},           {4,   "stat"},            {5,   "fstat"},
    {6,   "lstat"},           {7,   "poll"},            {8,   "lseek"},
    {9,   "mmap"},            {10,  "mprotect"},        {11,  "munmap"},
    {12,  "brk"},             {13,  "rt_sigaction"},    {14,  "rt_sigprocmask"},
    {15,  "rt_sigreturn"},    {16,  "ioctl"},           {17,  "pread64"},
    {18,  "pwrite64"},        {19,  "readv"},           {20,  "writev"},
    {21,  "access"},          {22,  "pipe"},            {23,  "select"},
    {24,  "sched_yield"},     {25,  "mremap"},          {26,  "msync"},
    {27,  "mincore"},         {28,  "madvise"},         {32,  "dup"},
    {33,  "dup2"},            {34,  "pause"},           {35,  "nanosleep"},
    {36,  "getitimer"},       {37,  "alarm"},           {38,  "setitimer"},
    {39,  "getpid"},          {40,  "sendfile"},        {41,  "socket"},
    {42,  "connect"},         {43,  "accept"},          {44,  "sendto"},
    {45,  "recvfrom"},        {46,  "sendmsg"},         {47,  "recvmsg"},
    {48,  "shutdown"},        {49,  "bind"},            {50,  "listen"},
    {51,  "getsockname"},     {52,  "getpeername"},     {53,  "socketpair"},
    {54,  "setsockopt"},      {55,  "getsockopt"},      {56,  "clone"},
    {57,  "fork"},            {58,  "vfork"},           {59,  "execve"},
    {60,  "exit"},            {61,  "wait4"},           {62,  "kill"},
    {63,  "uname"},           {72,  "fcntl"},           {73,  "flock"},
    {74,  "fsync"},           {75,  "fdatasync"},       {76,  "truncate"},
    {77,  "ftruncate"},       {78,  "getdents"},        {79,  "getcwd"},
    {80,  "chdir"},           {81,  "fchdir"},          {82,  "rename"},
    {83,  "mkdir"},           {84,  "rmdir"},           {85,  "creat"},
    {86,  "link"},            {87,  "unlink"},          {88,  "symlink"},
    {89,  "readlink"},        {90,  "chmod"},           {91,  "fchmod"},
    {92,  "chown"},           {93,  "fchown"},          {94,  "lchown"},
    {95,  "umask"},           {96,  "gettimeofday"},    {97,  "getrlimit"},
    {98,  "getrusage"},       {99,  "sysinfo"},         {100, "times"},
    {101, "ptrace"},          {102, "getuid"},          {104, "getgid"},
    {107, "geteuid"},         {108, "getegid"},         {110, "getppid"},
    {111, "getpgrp"},         {112, "setsid"},          {113, "setreuid"},
    {114, "setregid"},        {186, "gettid"},          {202, "futex"},
    {218, "set_tid_address"}, {228, "clock_gettime"},   {229, "clock_getres"},
    {230, "clock_nanosleep"}, {231, "exit_group"},      {232, "epoll_wait"},
    {233, "epoll_ctl"},       {234, "tgkill"},          {257, "openat"},
    {262, "newfstatat"},      {263, "unlinkat"},        {264, "renameat"},
    {267, "readlinkat"},      {270, "pselect6"},        {271, "ppoll"},
    {272, "unshare"},         {280, "utimensat"},       {281, "epoll_pwait"},
    {284, "eventfd"},         {291, "epoll_create1"},   {292, "dup3"},
    {293, "pipe2"},           {318, "getrandom"},       {332, "statx"},
};

const std::string kUnknown = "unknown";

} // namespace

const std::string& syscallName(long num) {
    auto it = kTable.find(num);
    return it != kTable.end() ? it->second : kUnknown;
}

} // namespace systrace
