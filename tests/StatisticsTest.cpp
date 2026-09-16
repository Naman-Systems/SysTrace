#include "Statistics.hpp"
#include <cassert>
#include <iostream>

int main() {
    systrace::Statistics stats;
    stats.start();

    stats.recordCall(0);
    stats.recordCall(0);
    stats.recordCall(1);

    auto snapshot = stats.snapshot(1234, "demo");
    assert(snapshot.pid == 1234);
    assert(snapshot.processName == "demo");
    assert(snapshot.totalCalls == 3);
    assert(!snapshot.topSyscalls.empty());
    assert(snapshot.topSyscalls.front().name == "read");
    assert(snapshot.topSyscalls.front().count == 2);

    stats.reset();
    auto resetSnapshot = stats.snapshot();
    assert(resetSnapshot.totalCalls == 0);
    assert(resetSnapshot.topSyscalls.empty());

    std::cout << "StatisticsTest passed\n";
    return 0;
}