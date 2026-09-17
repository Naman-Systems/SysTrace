#include "Exporter.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace systrace {

bool JsonExporter::exportData(const TraceSnapshot& snapshot,
                              const std::string& path) {
    try {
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
            spdlog::error("JsonExporter::exportData: Cannot open output file {}", path);
            return false;
        }

        out << j.dump(4) << '\n';
        return true;
    } catch (const std::exception& e) {
        spdlog::error("JsonExporter::exportData exception: {}", e.what());
        return false;
    }
}

void JsonExporter::exportJSON(const ISnapshotProvider& stats,
                              pid_t pid,
                              const std::string& processName,
                              const std::string& outputPath) {
    TraceSnapshot snapshot = stats.snapshot(pid, processName);
    if (!exportData(snapshot, outputPath)) {
        throw std::runtime_error("Cannot open output file: " + outputPath);
    }
}

} // namespace systrace
