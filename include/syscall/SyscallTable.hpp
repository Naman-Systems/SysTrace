#pragma once

#include <string>

namespace systrace {

class SyscallTable {
public:
    static std::string resolve(long syscallNumber);
};

} // namespace systrace