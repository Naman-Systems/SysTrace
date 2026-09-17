# SysTrace

> A Linux system call tracer with a live terminal dashboard — built in C++20.

SysTrace uses `ptrace` to intercept every system call a process makes and displays real-time statistics in a clean TUI. Built as a portfolio project to demonstrate **Operating Systems internals**, **Linux APIs**, **SOLID design principles**, **Design Patterns**, and **Modern C++20**.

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
│ [q] Quit  [s] Save JSON                                   │
└───────────────────────────────────────────────────────────┘
```

---

## Features

- **Attach to any process** by PID or launch a program directly
- **Live dashboard** — refreshes every 500 ms with top syscalls and a bar chart
- **Interactive TUI commands** — `[q]` to quit safely; `[s]` to export a snapshot JSON on demand
- **System call counting** — maps raw syscall numbers to names (80+ covered)
- **Runtime tracking** — shows elapsed time and total call count
- **JSON export** — saves a full session report on exit and on demand
- **Modular SOLID Architecture** — decoupled tracing, event bus, statistics, UI, commands, and controller
- **Unit Tested** — includes unit tests with mocks for offline execution without root privileges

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

### Run Tests

```bash
ctest --test-dir build --output-on-failure
```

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

Detailed architecture and design pattern documentation is available in [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md).

```
┌────────────────────────────────────────────────────────────────────────┐
│                          SysTraceController                            │
│  (Orchestrates lifecycle, dependencies, and command dispatching)       │
└───────┬─────────────────┬───────────────────┬──────────────────┬───────┘
        │ owns            │ notifies          │ reads snapshot   │ owns
        ▼                 ▼                   ▼                  ▼
  ┌───────────┐    ┌──────────────┐    ┌──────────────┐    ┌───────────┐
  │  ITracer  │───►│TraceEventBus │───►│  Statistics  │◄───│ Dashboard │
  │  (ptrace) │    │  (Subject)   │    │  (Observer)  │    │  (FTXUI)  │
  └─────┬─────┘    └──────────────┘    └──────┬───────┘    └─────┬─────┘
        │ registers                           │ snapshot         │ [s] / [q]
        ▼                                     ▼                  ▼
  ┌───────────┐                        ┌──────────────┐    ┌───────────┐
  │  Kernel   │                        │ JsonExporter │◄───│ ICommand  │
  └───────────┘                        └──────────────┘    └───────────┘
```

### Design Patterns Applied

| Pattern | Where | Purpose |
|---------|-------|---------|
| **Observer** | `TraceEventBus` (Subject) & `ITraceObserver` (`Statistics`) | Decouples ptrace event generation from metrics recording |
| **Factory** | `TracerFactory` (`create(...)`) | Encapsulates tracer instantiation and supports test mocks |
| **Strategy** | `IExporter` (`JsonExporter`) | Pluggable export formats without modifying caller logic |
| **Command** | `ICommand` (`QuitCommand`, `SaveSnapshotCommand`) | Encapsulates user actions triggered from the TUI |

### SOLID Principles Applied

| Principle | SysTrace Application |
|-----------|----------------------|
| **S** (Single Responsibility) | Distinct modules for process handling, ptrace loop, metrics calculation, TUI, and serialization |
| **O** (Open/Closed) | Exporters, observers, and UI commands can be extended without altering existing core classes |
| **L** (Liskov Substitution) | `MockTracer` cleanly substitutes `Tracer`; any `IExporter` satisfies snapshot export |
| **I** (Interface Segregation) | Focused interfaces: `ITracer`, `ISnapshotProvider`, `ITraceObserver`, `IExporter`, `ICommand` |
| **D** (Dependency Inversion) | `Dashboard` and `Controller` depend on pure virtual interfaces, not concrete implementations |

### Project Structure

```
SysTrace/
├── CMakeLists.txt              Build configuration with C++20 and CTest
├── docs/
│   ├── ARCHITECTURE.md         Detailed SOLID and pattern documentation
│   └── use.md                  Full setup and usage guide
├── include/                    Header files & interfaces
│   ├── core/
│   │   ├── SyscallEvent.hpp    Event value struct
│   │   └── TraceSnapshot.hpp   Thread-safe state snapshot struct
│   ├── CLI.hpp                 Argument parser
│   ├── Commands.hpp            QuitCommand and SaveSnapshotCommand
│   ├── Dashboard.hpp           FTXUI terminal UI
│   ├── Exporter.hpp            JSON exporter
│   ├── ICommand.hpp            Command pattern interface
│   ├── IExporter.hpp           Exporter strategy interface
│   ├── ISnapshotProvider.hpp   Snapshot interface for UI decoupling
│   ├── ITraceObserver.hpp      Observer pattern listener interface
│   ├── ITracer.hpp             Tracer interface
│   ├── Monitor.hpp             Abstract base class
│   ├── Process.hpp             OS process representation
│   ├── Statistics.hpp          Thread-safe metrics aggregator
│   ├── SyscallTable.hpp        Syscall number-to-name lookup
│   ├── SysTraceController.hpp  Application orchestrator
│   ├── TraceEventBus.hpp       Event bus subject
│   └── TracerFactory.hpp       Tracer factory
├── src/                        Implementation files
│   ├── CLI.cpp
│   ├── Commands.cpp
│   ├── Dashboard.cpp
│   ├── Exporter.cpp
│   ├── Process.cpp
│   ├── Statistics.cpp
│   ├── SyscallTable.cpp
│   ├── SysTraceController.cpp
│   ├── TraceEventBus.cpp
│   ├── Tracer.cpp
│   ├── TracerFactory.cpp
│   └── main.cpp                Application entry point
├── tests/                      Unit tests
│   ├── CommandTest.cpp         Tests QuitCommand and SaveSnapshotCommand
│   ├── EventBusTest.cpp        Tests observer registration and dispatch
│   ├── MockTracer.hpp          Mock tracer test double
│   ├── MockTracerTest.cpp      Tests tracer lifecycle and simulated syscalls
│   ├── StatisticsTest.cpp      Tests metrics and multithreaded recording
│   └── SyscallTableTest.cpp    Tests table lookups and unknown fallbacks
└── output/                     Generated JSON session reports
```

---

## Tech Stack

| Layer | Technology |
|-------|-----------|
| Language | C++20 |
| Build | CMake 3.20+ with CTest |
| Terminal UI | [FTXUI v5](https://github.com/ArthurSonzogni/FTXUI) |
| Logging | [spdlog v1.13](https://github.com/gabime/spdlog) |
| JSON | [nlohmann/json v3.11](https://github.com/nlohmann/json) |
| Linux APIs | `ptrace`, `waitpid`, `fork`, `execvp`, `/proc` |

---

## License

MIT
