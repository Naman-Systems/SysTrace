#include "TraceEventBus.hpp"
#include <atomic>
#include <cassert>
#include <iostream>

class TestObserver : public systrace::ITraceObserver {
public:
    void onSyscall(const systrace::SyscallEvent& event) override {
        ++callCount;
        lastSyscall = event.number;
    }

    std::atomic<uint64_t> callCount{0};
    std::atomic<long> lastSyscall{-1};
};

int main() {
    systrace::TraceEventBus bus;
    assert(bus.observerCount() == 0);

    TestObserver obs1;
    TestObserver obs2;

    bus.addObserver(obs1);
    bus.addObserver(obs2);
    assert(bus.observerCount() == 2);

    systrace::SyscallEvent event;
    event.number = 42;
    event.name = "test_call";
    bus.publish(event);

    assert(obs1.callCount == 1);
    assert(obs1.lastSyscall == 42);
    assert(obs2.callCount == 1);
    assert(obs2.lastSyscall == 42);

    bus.removeObserver(obs1);
    assert(bus.observerCount() == 1);

    event.number = 99;
    bus.publish(event);

    assert(obs1.callCount == 1);
    assert(obs2.callCount == 2);
    assert(obs2.lastSyscall == 99);

    bus.clear();
    assert(bus.observerCount() == 0);

    std::cout << "All TraceEventBus tests passed successfully.\n";
    return 0;
}
