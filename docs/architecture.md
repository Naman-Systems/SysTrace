# SysTrace Architecture

This document mirrors the project’s architecture guide and serves as the canonical design reference for the project.

## Overview

SysTrace is a Linux syscall monitor written in C++20. It uses `ptrace` to monitor an application, records syscall events, aggregates statistics, and renders a live terminal display.

The design separates the following responsibilities:

- process lifecycle management
- syscall observation
- event dispatch and subscription
- metrics aggregation
- UI rendering
- JSON export

## Module breakdown

### CLI

Parses flags such as:

- `--pid <PID>`
- `--output <path>`
- `--help`

The command-line layer decides whether the application should spawn a program or attach to an existing one.

### Process

Handles:

- process creation
- attach/detach behavior
- reading process metadata
- lifecycle state

### Tracer

The tracer is responsible for the syscall capture loop. It waits for traced process stops, reads registers, resolves syscall numbers, and emits events.

### Event bus

The event bus broadcasts each `SyscallEvent` to subscribed observers. This keeps the tracer decoupled from business logic like counting and reporting.

### Statistics

Collects:

- process name and pid
- total call count
- runtime
- per-syscall counts

### Dashboard

Renders the current trace state to the terminal with FTXUI. It refreshes periodically and allows the user to quit with `q`.

### Exporter

Serializes the `TraceSnapshot` to JSON for saving reports.

## High-level flow

```text
main
  -> CLI::parse
  -> Process::spawn / Process::attach
  -> TracerFactory::create
  -> TraceController::run
  -> PtraceTracer::traceLoop
  -> SyscallTable::resolve
  -> TraceEventBus::publish
  -> Statistics::onSyscall
  -> Dashboard::renderSnapshot
  -> optional JsonExporter::exportReport
```

## Key design patterns

- Observer: `TraceEventBus` and `ITraceObserver`
- Factory: `TracerFactory`
- Strategy: `IExporter` and `JsonExporter`
- Command: `QuitCommand`, `RefreshCommand`

## Summary

The project is structured to keep the OS interaction layer, the tracing engine, and the user experience as independent units. That separation makes it easier to extend, test, and understand.
