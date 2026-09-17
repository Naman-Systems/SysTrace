#include "CLI.hpp"
#include "Exporter.hpp"
#include "Process.hpp"
#include "Statistics.hpp"
#include "SysTraceController.hpp"
#include "TraceEventBus.hpp"
#include "TracerFactory.hpp"
#include <iostream>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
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
    } catch (const spdlog::spdlog_ex& ex) {
        auto fallbackLogger = spdlog::stderr_color_mt("systrace_fallback");
        spdlog::set_default_logger(fallbackLogger);
        spdlog::warn("File logger initialization failed ({}). Fallback to stderr.", ex.what());
    }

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

    auto stats = std::make_shared<systrace::Statistics>();
    auto eventBus = std::make_shared<systrace::TraceEventBus>();
    eventBus->addObserver(*stats);

    auto tracer = systrace::TracerFactory::create(std::move(process), eventBus);
    auto exporter = std::make_shared<systrace::JsonExporter>();

    systrace::SysTraceController controller(
        std::move(config),
        std::move(tracer),
        stats,
        eventBus,
        exporter
    );

    return controller.run();
}
