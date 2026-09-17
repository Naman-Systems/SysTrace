#include "Statistics.hpp"
#include <cassert>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    systrace::Statistics stats;
    stats.start();

    assert(stats.totalCalls() == 0);
    assert(stats.topCalls(5).empty());

    // Basic record
    stats.recordCall(0); // read
    stats.recordCall(0); // read
    stats.recordCall(1); // write

    assert(stats.totalCalls() == 3);

    const auto top = stats.topCalls(2);
    assert(top.size() == 2);
    assert(top[0].first == "read");
    assert(top[0].second == 2);
    assert(top[1].first == "write");
    assert(top[1].second == 1);

    // Snapshot
    const auto snap = stats.snapshot(1234, "bash");
    assert(snap.pid == 1234);
    assert(snap.processName == "bash");
    assert(snap.totalCalls == 3);
    assert(snap.runtimeSeconds >= 0.0);
    assert(snap.topSyscalls.size() == 2);
    assert(snap.topSyscalls[0].name == "read");
    assert(snap.topSyscalls[0].count == 2);

    // Concurrent multithreaded recording test
    constexpr int kNumThreads = 4;
    constexpr int kCallsPerThread = 1000;
    std::vector<std::thread> workers;
    workers.reserve(kNumThreads);

    for (int t = 0; t < kNumThreads; ++t) {
        workers.emplace_back([&stats]() {
            for (int i = 0; i < kCallsPerThread; ++i) {
                stats.recordCall(0);
            }
        });
    }

    for (auto& w : workers) {
        w.join();
    }

    assert(stats.totalCalls() == 3 + (kNumThreads * kCallsPerThread));

    // Reset
    stats.reset();
    assert(stats.totalCalls() == 0);
    assert(stats.topCalls(5).empty());

    std::cout << "All Statistics tests passed successfully.\n";
    return 0;
}