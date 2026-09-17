# SysTrace Architecture & Design Documentation

## 1. System Overview & Execution Flow

SysTrace is an extensible, modular Linux system call tracer built with Modern C++20. It attaches to a running process or launches a child process, intercepts system calls via `ptrace`, and displays live statistics in a terminal dashboard using FTXUI, with support for real-time JSON session export.

### Architectural Diagram

```mermaid
flowchart TD
    CLI["CLI Parser"] -->|"Config"| Controller["SysTraceController"]
    Controller -->|"owns"| Tracer["ITracer (Tracer / MockTracer)"]
    Controller -->|"owns"| Dashboard["Dashboard (FTXUI TUI)"]
    Controller -->|"owns"| Exporter["IExporter (JsonExporter)"]
    
    Tracer -->|"publishes SyscallEvent"| EventBus["TraceEventBus (Subject)"]
    EventBus -->|"notifies onSyscall"| Stats["Statistics (Observer & ISnapshotProvider)"]
    
    Dashboard -->|"reads TraceSnapshot"| Stats
    Dashboard -->|"triggers"| QuitCmd["QuitCommand (ICommand)"]
    Dashboard -->|"triggers"| SaveCmd["SaveSnapshotCommand (ICommand)"]
    
    QuitCmd -->|"stops"| Tracer
    SaveCmd -->|"exports TraceSnapshot"| Exporter
```

### Execution Flow
1. **Entry & CLI**: `main()` parses command line options into a `Config` structure via `CLI::parse()`.
2. **Logging**: Configures thread-safe file logging with `spdlog` (`systrace.log`), falling back gracefully to stderr color logging if file creation fails.
3. **Target Resolution**: Instantiates `Process` either by attaching to an existing PID or spawning a child process via `fork()` + `execvp()` + `PTRACE_TRACEME`.
4. **Dependency Injection**:
   - `Statistics` (`ITraceObserver`, `ISnapshotProvider`) is instantiated.
   - `TraceEventBus` is initialized, and `Statistics` is registered as an observer.
   - `TracerFactory::create(...)` constructs an `ITracer` instance.
   - `JsonExporter` (`IExporter`) is instantiated.
   - `SysTraceController` receives these dependencies via constructor injection.
5. **Tracing & Observation**:
   - The tracer thread runs `waitpid()` and `ptrace(PTRACE_SYSCALL, ...)` stops.
   - On syscall-stop (`SIGTRAP | 0x80`), registers (`orig_rax`) are inspected via `PTRACE_GETREGS`.
   - `SyscallEvent` is published onto `TraceEventBus`, which delivers it to `Statistics` outside of observer locks.
6. **TUI & Command Interaction**:
   - `Dashboard` reads consistent `TraceSnapshot` objects from `ISnapshotProvider`.
   - Keyboard events dispatch through `ICommand` instances (`QuitCommand` and `SaveSnapshotCommand`).
   - Pressing `'s'` immediately triggers `SaveSnapshotCommand`, saving the session report and updating the status message on the dashboard.
7. **Graceful Teardown & Export**:
   - Quitting detached processes safely detaches (`PTRACE_DETACH`).
   - On exit, if `--output <file>` was specified, a final JSON export is written.

---

## 2. Practical SOLID Principles Mapping

| Principle | Description & Implementation in SysTrace |
|-----------|------------------------------------------|
| **Single Responsibility Principle (SRP)** | - `Process`: Encapsulates OS process spawning, `/proc` PID inspection, and argument marshalling.<br>- `Tracer`: Dedicated solely to the `ptrace`/`waitpid` syscall interception loop.<br>- `TraceEventBus`: Responsible only for observer subscription and thread-safe event publishing.<br>- `Statistics`: Dedicated to atomic aggregation of syscall metrics and point-in-time snapshots.<br>- `Dashboard`: Responsible solely for FTXUI visual rendering and input capture.<br>- `JsonExporter`: Dedicated solely to JSON serialization of `TraceSnapshot`.<br>- `SysTraceController`: Dedicated to lifecycle orchestration and wiring commands. |
| **Open/Closed Principle (OCP)** | - New export targets (CSV, YAML, Prometheus) can implement `IExporter` without modifying `Dashboard`, `Statistics`, or `Tracer`.<br>- New event consumers (loggers, alerting, anomaly detectors) implement `ITraceObserver` and subscribe to `TraceEventBus` without touching the tracing engine.<br>- New UI shortcuts implement `ICommand`. |
| **Liskov Substitution Principle (LSP)** | - `ITracer`: `MockTracer` can substitute `Tracer` everywhere in unit tests and controllers without breaking functionality.<br>- `ISnapshotProvider`: Any provider of snapshots can back `Dashboard` and `IExporter`.<br>- `IExporter`: Any concrete exporter obeys the `exportData(snapshot, path)` contract. |
| **Interface Segregation Principle (ISP)** | - Interfaces are granular and focused:<br>  * `ITracer`: Lifecycle (`start`, `stop`, `isRunning`, `pid`, `processName`).<br>  * `ITraceObserver`: Event listener (`onSyscall`).<br>  * `ISnapshotProvider`: Snapshot retrieval (`snapshot`).<br>  * `IExporter`: Data persistence (`exportData`).<br>  * `ICommand`: User action execution (`execute`, `name`, `canExecute`).<br>- Consumers depend only on the narrow interfaces they need. |
| **Dependency Inversion Principle (DIP)** | - High-level modules (`SysTraceController`, `Dashboard`) depend on abstractions (`ITracer`, `ISnapshotProvider`, `IExporter`, `ICommand`), not concrete implementations.<br>- Dependencies are injected through constructors rather than instantiated internally. |

---

## 3. Design Patterns Mapping

| Design Pattern | Type | Implementation in SysTrace | Rationale |
|----------------|------|----------------------------|-----------|
| **Observer** | Behavioral | `TraceEventBus` (Subject) and `ITraceObserver` (Observer), implemented by `Statistics` | Decouples kernel syscall interception in `Tracer` from metrics calculation, logging, and visualization. |
| **Factory** | Creational | `TracerFactory` (`create(process, eventBus)`) | Encapsulates concrete tracer construction and facilitates substitution with test doubles (`MockTracer`). |
| **Strategy** | Behavioral | `IExporter` interface with `JsonExporter` concrete strategy | Encapsulates the serialization format, making export format interchangeable and extensible. |
| **Command** | Behavioral | `ICommand` with `QuitCommand` and `SaveSnapshotCommand` | Decouples UI keyboard input handling in FTXUI from core application actions and file I/O. Enables the `[s] Save JSON` shortcut. |

---

## 4. Concurrency & Thread-Safety Model

1. **Tracer Thread**: Executes the blocking `waitpid()` and `ptrace()` loop independently of the UI. Publishes events safely to `TraceEventBus`.
2. **Dashboard UI Thread**: FTXUI main event loop processes keyboard events and renders elements.
3. **UI Refresh Thread**: Periodically posts `ftxui::Event::Custom` (every 500 ms) to trigger UI redraws without blocking user input.
4. **Thread-Safe Snapshotting**: `Statistics::snapshot()` acquires a single mutex lock to atomically read the runtime, total calls, and top syscall frequencies, guaranteeing that all snapshot values represent a synchronized point in time.
5. **Deadlock Prevention in Event Bus**: `TraceEventBus::publish()` captures a copy of observer pointers under lock and notifies observers outside the lock.
