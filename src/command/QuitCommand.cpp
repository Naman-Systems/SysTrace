#include "command/QuitCommand.hpp"

namespace systrace {

QuitCommand::QuitCommand(
    std::atomic<bool>& running
)
    : running_(running) {
}

void QuitCommand::execute() {
    running_ = false;
}

} // namespace systrace