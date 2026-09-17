#pragma once

#include "IExporter.hpp"
#include "ISnapshotProvider.hpp"
#include <string>

namespace systrace {

class JsonExporter : public IExporter {
public:
    bool exportData(const TraceSnapshot& snapshot,
                    const std::string& path) override;

    void exportJSON(const ISnapshotProvider& stats,
                    pid_t pid,
                    const std::string& processName,
                    const std::string& outputPath);
};

} // namespace systrace
