# SysTrace

> A Linux system call tracer with a live terminal dashboard — built in C++20.

SysTrace uses `ptrace` to intercept every system call a process makes and displays real-time statistics in a clean TUI. Built as a portfolio project to demonstrate **Operating Systems internals**, **Linux APIs**, **OOP design**, and **Modern C++**.

```
┌─ SysTrace ──────────────── Linux System Call Monitor ──┐
│ PID: 12345  | Process: bash | Runtime: 8.3s | Calls: 972 │
├───────────────────────────────────────────────────────────┤
│ Top System Calls:                                         │
│  read            ████████████████████████████   412      │
│  write           ████████████████               231      │
│  openat          ████████                        98      │
│  close           ███████                         87      │
│  mmap            ████                            45      │
├───────────────────────────────────────────────────────────┤
│ [q] Quit                                                  │
└───────────────────────────────────────────────────────────┘
```

---

## Features

- **Attach to any process** by PID or launch a program directly
- **Live dashboard** — refreshes every 500 ms with top syscalls and a bar chart
- **System call counting** — maps raw syscall numbers to names (80+ covered)
- **Runtime tracking** — shows elapsed time and total call count
- **JSON export** — saves a full session report on exit
- **Clean architecture** — demonstrates Encapsulation, Inheritance, Polymorphism, Abstraction, and Composition

---

## Quick Start

### Prerequisites

| Requirement | Version | Notes |
|-------------|---------|-------|
| Linux x86_64 | — | ptrace and register layout are arch-specific |
| GCC | 13+ | Required for C++20 `std::format` |
| CMake | 3.20+ | `pip install cmake` if not available |
| Git | any | Used by CMake FetchContent |
| Internet | — | First build downloads dependencies |

### Build

```bash
git clone <repo-url>
cd SysTrace

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

Dependencies (**FTXUI**, **spdlog**, **nlohmann/json**) are fetched automatically.

---

## Usage

```bash
# Launch and trace a program
./build/systrace ls -la

# Attach to a running process
./build/systrace --pid 1234

# Save a JSON report on exit
./build/systrace bash --output output/report.json

# Help
./build/systrace --help
```

### Attaching to an existing process

If you get `Operation not permitted`, relax the ptrace scope:

```bash
echo 0 | sudo tee /proc/sys/kernel/yama/ptrace_scope
```

### JSON Report

```json
{
    "pid": 12345,
    "process": "ls",
    "total_calls": 42,
    "runtime_seconds": 0.012,
    "syscalls": [
        { "syscall": "openat", "count": 8 },
        { "syscall": "close",  "count": 7 },
        { "syscall": "read",   "count": 6 }
    ]
}
```

---

## Architecture

```
┌──────────┐    owns     ┌─────────┐   ptrace loop   ┌────────┐
│  main()  │ ──────────► │ Tracer  │ ──────────────► │ Kernel │
└──────────┘             └────┬────┘                 └────────┘
     │                        │ records
     │ shared_ptr             ▼
     │              ┌──────────────────┐
     └────────────► │   Statistics     │ (thread-safe)
                    └────────┬─────────┘
                             │ reads
                             ▼
                    ┌──────────────────┐
                    │    Dashboard     │ (FTXUI TUI)
                    └──────────────────┘
```

### OOP Design

| Principle | Where |
|-----------|-------|
| **Abstraction** | `Monitor` — pure virtual `start()` / `stop()` |
| **Inheritance** | `Tracer` inherits `Monitor` |
| **Polymorphism** | `Monitor*` dispatches to `Tracer` at runtime |
| **Encapsulation** | `Statistics` hides counters behind public methods |
| **Composition** | `Tracer` owns `Process`; `Dashboard` owns `Statistics` reference |

### Project Structure

```
SysTrace/
├── CMakeLists.txt
├── include/               Class headers
│   ├── Monitor.hpp        Abstract base class
│   ├── Process.hpp        OS process (attach or spawn)
│   ├── Statistics.hpp     Thread-safe syscall counters
│   ├── SyscallTable.hpp   Number → name lookup
│   ├── Tracer.hpp         ptrace tracer (inherits Monitor)
│   ├── Dashboard.hpp      FTXUI terminal UI
│   ├── Exporter.hpp       JSON report writer
│   └── CLI.hpp            Argument parser
├── src/                   Implementations + main.cpp
├── docs/
│   └── use.md             Full setup and usage guide
└── output/                JSON reports written here
```

---

## Tech Stack

| Layer | Technology |
|-------|-----------|
| Language | C++20 |
| Build | CMake 3.20+ |
| Terminal UI | [FTXUI v5](https://github.com/ArthurSonzogni/FTXUI) |
| Logging | [spdlog v1.13](https://github.com/gabime/spdlog) |
| JSON | [nlohmann/json v3.11](https://github.com/nlohmann/json) |
| Linux APIs | `ptrace`, `waitpid`, `fork`, `execvp`, `/proc` |

---

## How ptrace Works (in SysTrace)

1. **Attach** — `PTRACE_ATTACH` (for `--pid`) or `PTRACE_TRACEME` + `execvp` (for spawned process)
2. **Set options** — `PTRACE_O_TRACESYSGOOD` makes syscall-stops identifiable by `WSTOPSIG == SIGTRAP|0x80`
3. **Loop** — `PTRACE_SYSCALL` resumes the tracee; `waitpid` blocks until the next syscall stop
4. **Read registers** — `PTRACE_GETREGS` fills `user_regs_struct`; `orig_rax` = syscall number on entry
5. **Record** — syscall number looked up in the table; counter incremented in `Statistics`
6. **Detach** — `PTRACE_DETACH` on exit; tracee continues running

---

## License

MIT
