#pragma once

#include "core/Types.hpp"

namespace systrace {

class ITraceObserver {
public:
    virtual ~ITraceObserver() = default;

    virtual void onSyscall(const SyscallEvent& event) = 0;
};

} // namespace systrace