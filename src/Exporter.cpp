#include "Exporter.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>

namespace systrace {

bool JsonExporter::exportData(const TraceSnapshot& snapshot,
                              const std::string& path) {
    nlohmann::json j;
    j["pid"]             = snapshot.pid;
    j["process"]         = snapshot.processName;
    j["total_calls"]     = snapshot.totalCalls;
    j["runtime_seconds"] = snapshot.runtimeSeconds;

    auto callArray = nlohmann::json::array();
    for (const auto& call : snapshot.topSyscalls) {
        callArray.push_back({{"syscall", call.name}, {"count", call.count}});
    }
    j["syscalls"] = std::move(callArray);

    std::ofstream out(path);
    if (!out.is_open()) {
        return false;
    }

    out << j.dump(4) << '\n';
    return true;
}

void JsonExporter::exportJSON(const Statistics& stats,
                              pid_t pid,
                              const std::string& processName,
                              const std::string& outputPath) {
    TraceSnapshot snapshot = stats.snapshot(pid, processName);
    nlohmann::json j;
    if (!exportData(snapshot, outputPath)) {
        throw std::runtime_error("Cannot open output file: " + outputPath);
    }
}

} // namespace systrace
