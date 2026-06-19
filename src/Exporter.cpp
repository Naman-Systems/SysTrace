#include "Exporter.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>

namespace systrace {

void Exporter::exportJSON(const Statistics& stats,
                          pid_t pid,
                          const std::string& processName,
                          const std::string& outputPath) const {
    nlohmann::json j;
    j["pid"]             = pid;
    j["process"]         = processName;
    j["total_calls"]     = stats.totalCalls();
    j["runtime_seconds"] = stats.runtimeSeconds();

    auto calls = stats.topCalls(1000);
    auto callArray = nlohmann::json::array();
    for (const auto& [name, count] : calls) {
        callArray.push_back({{"syscall", name}, {"count", count}});
    }
    j["syscalls"] = std::move(callArray);

    std::ofstream out(outputPath);
    if (!out.is_open()) {
        throw std::runtime_error("Cannot open output file: " + outputPath);
    }
    out << j.dump(4) << '\n';
}

} // namespace systrace
