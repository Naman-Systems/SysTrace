#pragma once
#include "Statistics.hpp"
#include <string>
#include <sys/types.h>

namespace systrace {

class Exporter {
public:
    void exportJSON(const Statistics& stats,
                    pid_t pid,
                    const std::string& processName,
                    const std::string& outputPath) const;
};

} // namespace systrace
