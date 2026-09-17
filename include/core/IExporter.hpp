#pragma once

#include "core/Types.hpp"

#include <string>

namespace systrace {

class IExporter {
public:
    virtual ~IExporter() = default;

    virtual bool exportReport(
        const TraceSnapshot& snapshot,
        const std::string& path
    ) = 0;
};

} // namespace systrace