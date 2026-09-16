#include "CLI.hpp"
#include "Dashboard.hpp"
#include "Exporter.hpp"
#include "Process.hpp"
#include "Statistics.hpp"
#include "TraceEventBus.hpp"
#include "TracerFactory.hpp"
#include "Tracer.hpp"
#include <filesystem>
#include <iostream>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog.h>

int main(int argc, char* argv[]) {
    auto config = systrace::CLI::parse(argc, argv);

    if (config.help) {
        systrace::CLI::printHelp(argv[0]);
        return 0;
    }

    try {
        auto logger = spdlog::basic_logger_mt("systrace", "systrace.log", true);
        spdlog::set_default_logger(logger);
        spdlog::set_level(spdlog::level::warn);
    } catch (...) {}

    std::unique_ptr<systrace::Process> process;
    try {
        if (config.pid != -1) {
            process = std::make_unique<systrace::Process>(config.pid);
        } else {
            process = systrace::Process::spawn(config.program, config.programArgs);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    const pid_t traced_pid   = process->pid();
    const std::string traced_name = process->name();

    auto stats = std::make_shared<systrace::Statistics>();
    auto eventBus = std::make_shared<systrace::TraceEventBus>();
    eventBus->addObserver(*stats);
    auto tracer = systrace::TracerFactory::create(std::move(process), eventBus);

    stats->start();

    if (!config.outputFile.empty()) {
        auto parent = std::filesystem::path(config.outputFile).parent_path();
        if (!parent.empty()) std::filesystem::create_directories(parent);
    }

    systrace::Dashboard dashboard(
        stats,
        traced_pid,
        traced_name,
        [&tracer] { tracer->stop(); }
    );

    tracer->start();
    dashboard.run();
    tracer->stop();

    if (!config.outputFile.empty()) {
        try {
            systrace::JsonExporter{}.exportJSON(*stats, traced_pid, traced_name,
                                                 config.outputFile);
            std::cout << "Report saved to: " << config.outputFile << '\n';
        } catch (const std::exception& e) {
            std::cerr << "Export failed: " << e.what() << '\n';
        }
    }

    return 0;
}
