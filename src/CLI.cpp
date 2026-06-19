#include "CLI.hpp"
#include <iostream>
#include <stdexcept>

namespace systrace {

Config CLI::parse(int argc, char* argv[]) {
    Config cfg;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            cfg.help = true;
            return cfg;
        }

        if ((arg == "--pid" || arg == "-p") && i + 1 < argc) {
            cfg.pid = static_cast<pid_t>(std::stoi(argv[++i]));
            continue;
        }

        if ((arg == "--output" || arg == "-o") && i + 1 < argc) {
            cfg.outputFile = argv[++i];
            continue;
        }

        if (arg.substr(0, 1) != "-" && cfg.program.empty()) {
            cfg.program = arg;
            while (++i < argc) {
                cfg.programArgs.push_back(argv[i]);
            }
            break;
        }
    }

    if (cfg.pid == -1 && cfg.program.empty()) {
        cfg.help = true;
    }

    return cfg;
}

void CLI::printHelp(const std::string& progName) {
    std::cout
        << "Usage:\n"
        << "  " << progName << " --pid <PID>             Attach to a running process\n"
        << "  " << progName << " <program> [args...]     Launch and trace a program\n"
        << "\nOptions:\n"
        << "  -p, --pid <PID>        PID of the process to trace\n"
        << "  -o, --output <file>    Save a JSON report on exit\n"
        << "  -h, --help             Show this help message\n"
        << "\nExamples:\n"
        << "  " << progName << " --pid 1234\n"
        << "  " << progName << " ls -la\n"
        << "  " << progName << " --pid 5678 -o output/report.json\n";
}

} // namespace systrace
