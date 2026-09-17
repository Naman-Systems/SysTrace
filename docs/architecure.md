# SysTrace Architecture

SysTrace is a Linux-focused system call tracing tool built in C++20. It launches or attaches to a process, intercepts its syscall events using `ptrace`, aggregates runtime statistics, and renders a live dashboard in the terminal.

The project follows a modular architecture with clear boundaries between process management, tracing, statistics, event dispatch, user interface, and export.

## 1. High-level design

At a high level, the application has these responsibilities:

- Start or attach to a target process.
- Observe system calls via `ptrace`.
- Publish syscall events to observers.
- Aggregate totals and usage counts.
- Display a live dashboard to the user.
- Optionally export a JSON report.

The main program flow is:

1. Parse CLI arguments.
2. Create or attach to the target process.
3. Create a tracer and statistics collector.
4. Register the statistics observer on the tracer.
5. Start tracing and render the dashboard.
6. Stop tracing at exit or on user request.
7. Export JSON report when requested.

## 2. Core architectural layers

### Process layer

Located in:

- `include/process/Process.hpp`
- `src/process/Process.cpp`

This is the OS process wrapper. It is responsible for:

- Creating a child process through `fork` + `execvp`
- Attaching to a running process with `ptrace(PTRACE_ATTACH)`
- Reading the process name from `/proc/<pid>/comm`
- Managing attachment state
- Detaching from the traced process at shutdown

This layer isolates raw Linux process mechanics from the rest of the application.

### Tracer layer

Located in:

- `include/tracer/PtraceTracer.hpp`
- `src/tracer/PtraceTracer.cpp`
- `include/tracer/TracerFactory.hpp`
- `src/tracer/TracerFactory.cpp`

The tracer is the heart of the system. It uses `ptrace` to watch the target process and intercept syscall events. The key loop behavior is:

- Start tracing by setting `PTRACE_O_TRACESYSGOOD`
- Wait for stop events via `waitpid`
- Detect syscall events (`SIGTRAP | 0x80`)
- Read registers with `PTRACE_GETREGS`
- Resolve the raw syscall number to a name using `SyscallTable`
- Publish a `SyscallEvent` through the event bus

The tracer runs in its own thread so the UI can continue refreshing while tracing is active.

### Event bus and observer layer

Located in:

- `include/observer/TraceEventBus.hpp`
- `src/observer/TraceEventBus.cpp`
- `include/core/ITraceObserver.hpp`

The event bus implements the Observer pattern.

- `PtraceTracer` is the publisher.
- `Statistics` is an observer.
- Other components can subscribe and react to syscall events in the future.

This keeps the tracer independent from metrics logic and makes the design extensible.

### Statistics layer

Located in:

- `include/statistics/Statistics.hpp`
- `src/statistics/Statistics.cpp`
- `include/core/Types.hpp`

`Statistics` records the following data:

- total syscall count
- runtime duration
- syscall frequency map by name
- process pid and process name

The class stores counters in a mutex-protected map and exposes a `TraceSnapshot` that can be read by the UI and exporter.

### Exporter layer

Located in:

- `include/exporter/JsonExporter.hpp`
- `src/exporter/JsonExporter.cpp`
- `include/core/IExporter.hpp`

The exporter generates JSON summaries of the trace session. This is used both for on-demand export and final report writing.

### UI layer

Located in:

- `include/ui/Dashboard.hpp`
- `src/ui/Dashboard.cpp`

The terminal dashboard uses FTXUI to render a live view of the current snapshot.

It shows:

- pid
- process name
- runtime in seconds
- total syscall call count
- top syscall entries with simple bar visualization

The dashboard listens for the `q` key to quit cleanly.

### CLI and orchestration layer

Located in:

- `include/cli/CLI.hpp`
- `src/cli/CLI.cpp`
- `include/controller/TraceController.hpp`
- `src/controller/TraceController.cpp`
- `src/main.cpp`

The CLI handles argument parsing and help output. `TraceController` then ties together:

- tracer
- statistics observer
- exporter

This is the orchestration boundary for the whole tool. It starts tracing, stops it, and exposes a snapshot used by the dashboard.

## 3. Design patterns used

### Observer pattern

Used by the event bus and the statistics collector.

- `TraceEventBus` acts as the subject.
- `Statistics` acts as an observer.
- `PtraceTracer` publishes `SyscallEvent` values.

This decouples syscall capture from metric calculation.

### Factory pattern

The tracer is created through `TracerFactory`.

- `TracerFactory::create(...)` hides concrete tracer construction.
- The system can swap implementations without changing the controller logic.

### Strategy pattern

The exporter interface allows the app to swap reporting implementations.

- `IExporter` defines a common contract.
- `JsonExporter` implements it.

### Command pattern

The command classes represent UI actions such as quit and refresh.

- `QuitCommand.hpp` / `QuitCommand.cpp`
- `RefreshCommand.hpp` / `RefreshCommand.cpp`

This keeps user actions small, isolated, and easy to extend.

## 4. Data model

The main shared data structures are defined in `include/core/Types.hpp`.

### `SyscallEvent`

Represents one observed system call:

- `syscall_number`
- `syscall_name`

### `SyscallStat`

Represents aggregated syscall usage:

- `name`
- `count`

### `TraceSnapshot`

This is the UI/export snapshot, containing:

- `pid`
- `process_name`
- `total_calls`
- `runtime_seconds`
- `syscalls`

The snapshot is the canonical state the dashboard renders and the exporter serializes.

## 5. Lifecycle flow

A normal session follows this pattern:

```text
CLI parse
  -> spawn or attach to process
  -> create tracer
  -> register statistics observer
  -> start timer
  -> tracer thread begins ptrace loop
  -> each syscall triggers eventBus.publish(...)
  -> Statistics counts and updates snapshot
  -> Dashboard renders every 500 ms
  -> q exits and calls stop()
  -> optional JSON export
```

## 6. Dependency and build structure

The project uses CMake with FetchContent to download:

- FTXUI for the terminal UI
- spdlog for logging
- nlohmann/json for JSON serialization

The build output is generated as `build/systrace`.

## 7. Strengths of the architecture

This architecture is intentionally simple and educational:

- low coupling between the tracing engine and the UI
- observer-based metric updates
- isolated OS-specific logic in `Process` and `PtraceTracer`
- pluggable exporters and commands
- clean start/stop lifecycle for the traced process

## 8. Typical extension points

The current design makes future work easy:

- add a different export format (CSV, YAML, SQLite)
- add filtering for selected syscalls
- add per-thread tracing details
- add a stats panel for latency or syscall grouping
- add command support for pause, resume, and snapshot export

## 9. Summary

SysTrace is a compact C++ project that demonstrates real Linux tracing behavior in a clean layered architecture. Its key idea is simple: observe raw system calls with `ptrace`, turn them into stream events, aggregate metrics, and display a real-time dashboard without tightly coupling the tracing subsystem to the user interface.

This makes the project useful both as a practical tracing tool and as a good demonstration of systems programming, design patterns, and modern C++ architecture.
