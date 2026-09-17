#pragma once

#include "core/ICommand.hpp"

#include <functional>

namespace systrace {

class RefreshCommand final : public ICommand {
public:
    explicit RefreshCommand(
        std::function<void()> callback
    );

    void execute() override;

private:
    std::function<void()> callback_;
};

} // namespace systrace