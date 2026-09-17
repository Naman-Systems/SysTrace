#pragma once

#include "core/TraceSnapshot.hpp"
#include <string>
#include <sys/types.h>

namespace systrace {

class ISnapshotProvider {
public:
    virtual ~ISnapshotProvider() = default;
    virtual TraceSnapshot snapshot(pid_t pid = -1, const std::string& processName = {}) const = 0;
};

} // namespace systrace
