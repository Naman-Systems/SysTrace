#pragma once
#include <string>
#include <vector>
#include <sys/types.h>

namespace systrace {

struct Config {
    pid_t pid = -1;
    std::string program;
    std::vector<std::string> programArgs;
    std::string outputFile;
    bool help = false;
};

class CLI {
public:
    static Config parse(int argc, char* argv[]);
    static void printHelp(const std::string& progName);
};

} // namespace systrace
