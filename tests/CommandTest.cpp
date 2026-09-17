#include "Commands.hpp"
#include "Exporter.hpp"
#include "Statistics.hpp"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>

int main() {
    // 1. QuitCommand test
    bool quitCalled = false;
    systrace::QuitCommand quitCmd([&quitCalled]() { quitCalled = true; });
    assert(quitCmd.name() == "Quit");
    assert(quitCmd.canExecute());
    quitCmd.execute();
    assert(quitCalled);

    // 2. SaveSnapshotCommand test
    auto stats = std::make_shared<systrace::Statistics>();
    stats->start();
    stats->recordCall(0); // read
    stats->recordCall(1); // write

    auto exporter = std::make_shared<systrace::JsonExporter>();
    const std::string testPath = "output/test_command_output.json";

    // Clean any preexisting test file
    std::filesystem::remove(testPath);

    bool saveSucceeded = false;
    std::string resultPath;
    systrace::SaveSnapshotCommand saveCmd(
        stats,
        9999,
        "test_proc",
        exporter,
        testPath,
        [&saveSucceeded, &resultPath](bool ok, const std::string& info) {
            saveSucceeded = ok;
            resultPath = info;
        }
    );

    assert(saveCmd.name() == "Save Snapshot");
    assert(saveCmd.canExecute());
    saveCmd.execute();

    assert(saveSucceeded);
    assert(resultPath == testPath);
    assert(std::filesystem::exists(testPath));

    // Verify JSON content
    std::ifstream in(testPath);
    nlohmann::json j;
    in >> j;
    assert(j["pid"] == 9999);
    assert(j["process"] == "test_proc");
    assert(j["total_calls"] == 2);
    assert(j["syscalls"].size() == 2);

    // Cleanup
    in.close();
    std::filesystem::remove(testPath);

    std::cout << "All Command tests passed successfully.\n";
    return 0;
}
