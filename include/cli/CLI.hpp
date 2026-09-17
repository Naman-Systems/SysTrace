#pragma once

#include <sys/types.h>

#include <string>
#include <vector>

namespace systrace {

struct CLIOptions {
    bool help{false};

    bool attach{false};

    pid_t pid{0};

    std::string outputPath;

    std::vector<std::string> command;
};

class CLI {
public:
    static CLIOptions parse(
        int argc,
        char* argv[]
    );

    static void printHelp();
};

} // namespace systrace