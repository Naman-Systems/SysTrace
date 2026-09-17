#pragma once

#include "core/IExporter.hpp"

namespace systrace {

class JsonExporter final : public IExporter {
public:
    bool exportReport(
        const TraceSnapshot& snapshot,
        const std::string& path
    ) override;
};

} // namespace systrace