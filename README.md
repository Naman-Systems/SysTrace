# SysTrace

SysTrace is a lightweight Linux system-call tracer built in C++20. It can launch a process or attach to an existing one, observe the syscalls it makes, and show a live terminal dashboard with totals and frequency counts.

It is designed to be both practical and educational: the tool demonstrates Linux tracing with `ptrace`, event-driven monitoring, and a modular C++ architecture.

## What the tool does

- traces a target process or command in real time
- tracks syscall frequency by name
- displays live runtime and total call counts
- renders a terminal dashboard using FTXUI
- exports a final JSON report when requested

## Benefits

- helps understand how a process interacts with the Linux kernel
- is useful for debugging and runtime analysis
- gives a fast view of high-frequency syscall usage
- demonstrates systems programming and modern C++ design patterns
- works well as a learning project for OS internals and monitoring tools

## Project status

This repository contains the current implementation and source layout for the tracing tool. The project is organized into process management, tracing, event dispatch, statistics, UI, and export layers.

## Prerequisites

- Linux-based system
- C++20 compiler
- CMake 3.20+
- Git
- Internet access for the first dependency fetch

## Build

```bash
git clone <repo-url>
cd SysTrace
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

The resulting executable is:

```bash
./build/systrace
```

## Usage

### Launch a program and trace it

```bash
./build/systrace ls -la
```

### Attach to an existing process by PID

```bash
./build/systrace --pid 1234
```

### Export the final trace as JSON

```bash
./build/systrace bash --output output/report.json
```

### Show help

```bash
./build/systrace --help
```

## Keyboard controls in the dashboard

- `q` or `Q`: quit the dashboard and stop tracing

## Troubleshooting

If ptrace access is blocked by the system:

```bash
echo 0 | sudo tee /proc/sys/kernel/yama/ptrace_scope
```

If the target PID is invalid or the process is not accessible, the tool will fail to attach.

## Documentation

- Architecture overview: [docs/architecure.md](docs/architecure.md)
- User guide: [docs/user.md](docs/user.md)

## Project structure

```text
SysTrace/
├── CMakeLists.txt
├── README.md
├── docs/
│   ├── architecture.md
│   ├── architecure.md
│   └── user.md
├── include/
│   ├── cli/
│   ├── command/
│   ├── controller/
│   ├── core/
│   ├── exporter/
│   ├── observer/
│   ├── process/
│   ├── statistics/
│   ├── syscall/
│   ├── tracer/
│   └── ui/
├── src/
│   ├── cli/
│   ├── command/
│   ├── controller/
│   ├── exporter/
│   ├── observer/
│   ├── process/
│   ├── statistics/
│   ├── syscall/
│   ├── tracer/
│   ├── ui/
│   └── main.cpp
├── output/
└── build/
```

## Tech stack

- C++20
- CMake
- FTXUI for the terminal dashboard
- spdlog for logging
- nlohmann/json for JSON export
- Linux `ptrace` and `/proc` APIs

## License

This project is provided for learning and experimentation. Review the repository license before publishing or reusing it in a production environment.

