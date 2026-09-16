#include "SyscallTable.hpp"
#include <cassert>
#include <iostream>

int main() {
    assert(systrace::syscallName(0) == "read");
    assert(systrace::syscallName(1) == "write");
    assert(systrace::syscallName(999999) == "unknown");

    std::cout << "SyscallTableTest passed\n";
    return 0;
}