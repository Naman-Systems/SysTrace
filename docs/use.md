# SysTrace — Setup & Usage Guide

---

## What Is SysTrace?

SysTrace is a Linux command-line tool that attaches to a process, intercepts every system call it makes using `ptrace`, and displays live statistics in a terminal dashboard.

```
┌─ SysTrace ────────────────── Linux System Call Monitor ─┐
│ PID: 12345  | Process: bash | Runtime: 8.3s | Calls: 972 │
├──────────────────────────────────────────────────────────┤
│ Top System Calls:                                        │
│  read            ████████████████████████████   412     │
│  write           ████████████████               231     │
│  openat          ████████                        98     │
│  close           ███████                         87     │
│  mmap            ████                            45     │
├──────────────────────────────────────────────────────────┤
│ [q] Quit  [s] Save JSON                                  │
└──────────────────────────────────────────────────────────┘
```

---

## What You Need

### Operating System
- **Linux only** (Ubuntu 20.04+ recommended)
- **Architecture: x86_64 only** (syscall numbers and register names are CPU-specific)

### Compiler
- **GCC 13 or newer** — required for C++20 `std::format`
  ```bash
  gcc --version        # must be 13+
  ```
  Install on Ubuntu:
  ```bash
  sudo apt install gcc g++
  ```

### Build Tools
- **CMake 3.20 or newer**
  ```bash
  cmake --version
  ```
  Install via pip if not available:
  ```bash
  pip install cmake --break-system-packages
  ```

- **make / ninja**
  ```bash
  sudo apt install build-essential
  ```

### Other Requirements
- **Git** — CMake's `FetchContent` uses git to download dependencies
  ```bash
  sudo apt install git
  ```
- **Internet connection** — needed the first time to download FTXUI, spdlog, and nlohmann/json
- **~300 MB disk space** — for downloaded sources and build artifacts

### Runtime Permissions
- To **launch and trace a new program**: no special permissions needed
- To **attach to an existing process** (`--pid`): you may need to relax `ptrace_scope`
  ```bash
  # Check current scope (0 = unrestricted, 1 = parent-only, 2 = admin only)
  cat /proc/sys/kernel/yama/ptrace_scope

  # Temporarily allow attaching to any process (resets on reboot)
  echo 0 | sudo tee /proc/sys/kernel/yama/ptrace_scope
  ```

---

## Build Instructions

### Step 1 — Navigate to the project
```bash
cd /path/to/SysTrace
```

### Step 2 — Configure
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
```

This downloads all dependencies automatically (FTXUI, spdlog, nlohmann/json).  
First run takes ~3–5 minutes depending on your internet speed.

### Step 3 — Compile
```bash
cmake --build build -j$(nproc)
```

The binary is placed at `build/systrace`.

### Optional: Add to PATH
```bash
# For the current session
export PATH="$PATH:/path/to/SysTrace/build"

# Or create a symlink
sudo ln -sf /path/to/SysTrace/build/systrace /usr/local/bin/systrace
```

---

## Usage

### Show Help
```bash
./build/systrace --help
```

```
Usage:
  ./build/systrace --pid <PID>             Attach to a running process
  ./build/systrace <program> [args...]     Launch and trace a program

Options:
  -p, --pid <PID>        PID of the process to trace
  -o, --output <file>    Save a JSON report on exit
  -h, --help             Show this help message
```

---

### Mode 1 — Launch and Trace a Program

SysTrace starts the program itself and traces it from the first instruction.

```bash
# Trace 'ls -la'
./build/systrace ls -la

# Trace a long-running program
./build/systrace bash

# Trace with output report
./build/systrace python3 script.py -o output/report.json
```

---

### Mode 2 — Attach to a Running Process

Find the PID of an already-running process and attach to it.

```bash
# Find a PID
pgrep -x bash         # find a bash process
ps aux | grep firefox

# Attach
./build/systrace --pid 1234

# Attach and save report
./build/systrace --pid 1234 --output output/session.json
```

> **Note:** Attaching to a process you don't own (different UID) requires `CAP_SYS_PTRACE` or `ptrace_scope=0`. See Permissions section above.

---

### Mode 3 — Save a JSON Report

Pass `--output <file>` to export statistics when you quit.

```bash
./build/systrace ls -la --output output/ls_report.json
```

Example output (`output/ls_report.json`):
```json
{
    "pid": 12345,
    "process": "ls",
    "total_calls": 42,
    "runtime_seconds": 0.012,
    "syscalls": [
        { "syscall": "openat",   "count": 8 },
        { "syscall": "close",    "count": 7 },
        { "syscall": "read",     "count": 6 },
        { "syscall": "write",    "count": 4 },
        { "syscall": "mmap",     "count": 3 }
    ]
}
```

The `output/` directory is created automatically.

---

## Dashboard Controls

| Key | Action |
|-----|--------|
| `q` or `Q` | Quit SysTrace, detach from the process |

> The traced process continues running after you detach (for `--pid` mode). For launched programs, the program may exit on its own.

---

## Troubleshooting

### "PTRACE_ATTACH failed: Operation not permitted"
Your system's `ptrace_scope` is blocking the attach.
```bash
echo 0 | sudo tee /proc/sys/kernel/yama/ptrace_scope
```

### "fork() failed: Cannot allocate memory"
System is out of resources. Check with `free -h` and `ulimit -u`.

### Dashboard appears broken / garbled
Your terminal doesn't support the required ANSI escape codes. Try a modern terminal emulator: gnome-terminal, kitty, alacritty, or xterm.

### "cmake: command not found"
Install CMake:
```bash
pip install cmake --break-system-packages
# or
sudo apt install cmake
```

### Build fails with "'format' is not a member of 'std'"
Your GCC is older than 13. Upgrade:
```bash
sudo apt install gcc-13 g++-13
export CC=gcc-13 CXX=g++-13
cmake -S . -B build   # reconfigure
```

### FetchContent fails (network error)
You need internet access for the first build. After that, dependencies are cached in `build/_deps/` and won't be re-downloaded.

---

## Clean Rebuild

```bash
rm -rf build/
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

---

## Project Structure (Quick Reference)

```
SysTrace/
├── CMakeLists.txt      Build configuration
├── include/            Class headers
├── src/                Class implementations + main.cpp
├── docs/               Documentation (this file)
├── output/             JSON reports go here
└── build/              Generated by CMake (not committed)
    └── systrace        The compiled binary
```
