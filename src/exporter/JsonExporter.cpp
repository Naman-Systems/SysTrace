#include "exporter/JsonExporter.hpp"

#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

#include <fstream>

namespace systrace {

bool JsonExporter::exportReport(
    const TraceSnapshot& snapshot,
    const std::string& path
) {

    nlohmann::json report;

    report["pid"] = snapshot.pid;
    report["process"] = snapshot.process_name;
    report["total_calls"] = snapshot.total_calls;
    report["runtime_seconds"] = snapshot.runtime_seconds;

    report["syscalls"] = nlohmann::json::array();

    for (const auto& syscall : snapshot.syscalls) {

        report["syscalls"].push_back({
            {"syscall", syscall.name},
            {"count", syscall.count}
        });
    }

    std::ofstream file(path);

    if (!file) {

        spdlog::error(
            "Failed to open output file: {}",
            path
        );

        return false;
    }

    file << report.dump(4);

    spdlog::info(
        "Report exported to {}",
        path
    );

    return true;
}

} // namespace systrace