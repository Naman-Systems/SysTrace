#pragma once

#include "core/ICommand.hpp"

#include <atomic>

namespace systrace {

class QuitCommand final : public ICommand {
public:
    explicit QuitCommand(std::atomic<bool>& running);

    void execute() override;

private:
    std::atomic<bool>& running_;
};

} // namespace systrace