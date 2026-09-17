#include "SyscallTable.hpp"
#include <cassert>
#include <iostream>

int main() {
    assert(systrace::syscallName(0) == "read");
    assert(systrace::syscallName(1) == "write");
    assert(systrace::syscallName(2) == "open");
    assert(systrace::syscallName(3) == "close");
    assert(systrace::syscallName(9) == "mmap");
    assert(systrace::syscallName(257) == "openat");
    assert(systrace::syscallName(99999) == "unknown");
    assert(systrace::syscallName(-1) == "unknown");

    std::cout << "All SyscallTable tests passed successfully.\n";
    return 0;
}