# SysTrace User Guide

SysTrace is a Linux terminal tool that monitors system calls made by a process and shows live statistics in a dashboard. It is useful for understanding what a program is doing under the hood, debugging process behavior, and collecting a quick syscall summary for analysis.

## 1. What users can do with SysTrace

With SysTrace, you can:

- launch a new program and trace its system calls in real time
- attach to an already-running process and inspect its syscall activity
- watch live totals and the most frequently used syscalls
- quit the dashboard safely with the keyboard
- export the final snapshot as a JSON report

This makes it useful for:

- system debugging
- learning how a program interacts with the Linux kernel
- observing process behavior during startup or execution
- collecting a quick syscall summary for analysis or reporting

## 2. Benefits of the tool

### Practical benefits

- live visibility into process activity
- quick process-level behavior monitoring
- low overhead for interactive debugging sessions
- easy JSON export for downstream analysis
- intuitive dashboard without needing a GUI

### Learning benefits

SysTrace is also a great educational tool because it shows:

- how `ptrace` works at a low level
- how syscall numbers map to names
- how event-driven architecture can model runtime monitoring
- how a terminal dashboard can present real-time system state

## 3. Requirements

SysTrace is designed for Linux.

### Required software

- Linux operating system
- C++20 compiler
- CMake 3.20+
- Git
- Internet access for fetching build dependencies on the first build

### System capability

Because SysTrace relies on `ptrace`, your system must allow tracing of the target process. On some Linux distributions, `ptrace_scope` may restrict it.

## 4. Setup and build

From the project root:

```bash
git clone <repo-url>
cd SysTrace
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

This will build the binary as:

```bash
./build/systrace
```

## 5. Basic usage

### Launch a program and trace it

```bash
./build/systrace ls -la
```

This launches `ls -la` under the tracer and shows the live syscall dashboard.

### Trace a running process by PID

```bash
./build/systrace --pid 1234
```

This attaches to an already-running process and begins tracing it.

### Save a report to JSON

```bash
./build/systrace bash --output output/report.json
```

This writes a final trace summary to the target JSON file.

### Show help

```bash
./build/systrace --help
```

## 6. How the dashboard works

When the tool is running, the terminal dashboard displays:

- PID of the traced process
- process name
- runtime duration
- total number of syscalls seen
- top syscall names with counts
- a simple bar chart for frequency comparison

### Available keyboard actions

- `q` or `Q` - quit the dashboard and stop tracing

## 7. Typical scenarios

### Monitoring a shell command

```bash
./build/systrace bash
```

This is useful for seeing how a shell command behaves while it runs.

### Analyzing a long-running tool

```bash
./build/systrace --pid 2501
```

This is helpful when the process already exists and you want to inspect it without restarting it.

### Exporting a report for later review

```bash
./build/systrace python app.py --output output/python-trace.json
```

## 8. Troubleshooting

### `Operation not permitted`

If ptrace fails because of OS restrictions, check ptrace permissions:

```bash
echo 0 | sudo tee /proc/sys/kernel/yama/ptrace_scope
```

This can allow tracing for a local session, depending on the Linux configuration.

### Process not found

If you pass a PID that no longer exists or is inaccessible, the tool will fail to attach. Check the process is still running and you have permission to inspect it.

### Output path issues

If you pass `--output`, make sure the directory exists or is writable. For example:

```bash
mkdir -p output
./build/systrace ls --output output/ls-report.json
```

## 9. Example JSON report

```json
{
  "pid": 12345,
  "process": "ls",
  "total_calls": 42,
  "runtime_seconds": 0.012,
  "syscalls": [
    { "syscall": "openat", "count": 8 },
    { "syscall": "close", "count": 7 },
    { "syscall": "read", "count": 6 }
  ]
}
```

## 10. Summary

SysTrace is a lightweight, Linux-native tracing tool that helps users understand process behavior by capturing real-time syscall patterns. It is especially useful for learning, debugging, and generating basic syscall insights from live system activity.

For deeper implementation details, see:

- [docs/architecure.md](architecure.md)
- [docs/architecture.md](architecture.md)
