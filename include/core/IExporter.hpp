#pragma once

#include "core/TraceSnapshot.hpp"
#include <string>

namespace systrace {

class IExporter {
public:
    virtual ~IExporter() = default;

    virtual bool exportData(const TraceSnapshot& snapshot,
                            const std::string& path) = 0;
};

} // namespace systrace