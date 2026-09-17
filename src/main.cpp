#include "cli/CLI.hpp"
#include "controller/TraceController.hpp"
#include "exporter/JsonExporter.hpp"
#include "process/Process.hpp"
#include "tracer/TracerFactory.hpp"
#include "ui/Dashboard.hpp"

#include <spdlog/spdlog.h>

#include <filesystem>
#include <iostream>
#include <memory>

int main(int argc, char* argv[]) {

    try {

        const auto options =
            systrace::CLI::parse(
                argc,
                argv
            );

        if (options.help ||
            (options.command.empty() &&
             !options.attach)) {

            systrace::CLI::printHelp();

            return 0;
        }

        std::unique_ptr<systrace::Process> process;

        if (options.attach) {

            process =
                std::make_unique<systrace::Process>(
                    options.pid
                );

            spdlog::info(
                "Attaching to PID {}",
                options.pid
            );

            if (!process->attach()) {

                spdlog::error(
                    "Failed to attach to PID {}",
                    options.pid
                );

                return 1;
            }
        }
        else {

            process =
                std::make_unique<systrace::Process>(
                    0
                );

            spdlog::info(
                "Starting program: {}",
                options.command.front()
            );

            if (!process->spawn(
                    options.command
                )) {

                spdlog::error(
                    "Failed to start target process"
                );

                return 1;
            }
        }

        const pid_t pid =
            process->pid();

        const std::string processName =
            process->name();

        auto tracer =
            systrace::TracerFactory::create(
                std::move(process)
            );

        auto statistics =
            std::make_unique<
                systrace::Statistics
            >(
                pid,
                processName
            );

        auto exporter =
            std::make_unique<
                systrace::JsonExporter
            >();

        systrace::TraceController controller(
            std::move(tracer),
            std::move(statistics),
            std::move(exporter)
        );

        controller.run();

        systrace::Dashboard dashboard(
            [&controller] {
                return controller.snapshot();
            },
            [&controller] {
                controller.stop();
            }
        );

        dashboard.run();

        controller.stop();

        if (!options.outputPath.empty()) {

            systrace::JsonExporter finalExporter;

            finalExporter.exportReport(
                controller.snapshot(),
                options.outputPath
            );
        }

        return 0;
    }
    catch (const std::exception& exception) {

        spdlog::error(
            "Fatal error: {}",
            exception.what()
        );

        return 1;
    }
}