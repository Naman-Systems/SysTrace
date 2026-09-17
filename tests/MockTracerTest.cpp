#include "MockTracer.hpp"
#include "Statistics.hpp"
#include "TraceEventBus.hpp"
#include <cassert>
#include <iostream>
#include <memory>

int main() {
    auto eventBus = std::make_shared<systrace::TraceEventBus>();
    auto stats = std::make_shared<systrace::Statistics>();
    eventBus->addObserver(*stats);

    systrace::MockTracer tracer(4321, "demo_proc", eventBus);

    assert(tracer.pid() == 4321);
    assert(tracer.processName() == "demo_proc");
    assert(!tracer.isRunning());

    tracer.start();
    assert(tracer.isRunning());

    // Emit simulated syscalls
    tracer.emitSyscall(0, "read");
    tracer.emitSyscall(1, "write");
    tracer.emitSyscall(0, "read");

    assert(stats->totalCalls() == 3);
    const auto snap = stats->snapshot(tracer.pid(), tracer.processName());
    assert(snap.pid == 4321);
    assert(snap.processName == "demo_proc");
    assert(!snap.topSyscalls.empty());
    assert(snap.topSyscalls[0].name == "read");
    assert(snap.topSyscalls[0].count == 2);

    tracer.stop();
    assert(!tracer.isRunning());

    std::cout << "All MockTracer tests passed successfully.\n";
    return 0;
}
