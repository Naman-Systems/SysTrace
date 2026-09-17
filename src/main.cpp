#include "cli/CLI.hpp"

#include <iostream>
#include <stdexcept>

namespace systrace {

CLIOptions CLI::parse(
    int argc,
    char* argv[]
) {

    CLIOptions options;

    for (int i = 1; i < argc; ++i) {

        const std::string argument = argv[i];

        if (argument == "--help" ||
            argument == "-h") {

            options.help = true;
        }
        else if (argument == "--pid") {

            if (i + 1 >= argc) {
                throw std::runtime_error(
                    "--pid requires a value"
                );
            }

            options.attach = true;

            options.pid =
                static_cast<pid_t>(
                    std::stol(argv[++i])
                );
        }
        else if (argument == "--output") {

            if (i + 1 >= argc) {
                throw std::runtime_error(
                    "--output requires a path"
                );
            }

            options.outputPath = argv[++i];
        }
        else {

            for (int j = i; j < argc; ++j) {
                options.command.emplace_back(
                    argv[j]
                );
            }

            break;
        }
    }

    return options;
}

void CLI::printHelp() {

    std::cout << R"(SysTrace - Linux System Call Tracer

Usage:

  systrace <program> [args...]

  systrace --pid <PID>

Options:

  --pid <PID>       Attach to running process
  --output <file>   Export JSON report
  --help            Show help

Examples:

  systrace ls -la

  systrace bash

  systrace --pid 1234

  systrace ls -la --output output/report.json

)";
}

} // namespace systrace