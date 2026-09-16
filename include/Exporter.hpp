#pragma once

#include "Statistics.hpp"
#include "IExporter.hpp"
#include <string>

namespace systrace {

class JsonExporter : public IExporter {
public:
    bool exportData(const TraceSnapshot& snapshot,
                    const std::string& path) override;

    void exportJSON(const Statistics& stats,
                    pid_t pid,
                    const std::string& processName,
                    const std::string& outputPath);
};

} // namespace systrace
