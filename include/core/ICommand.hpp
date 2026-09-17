#pragma once

namespace systrace {

class ICommand {
public:
    virtual ~ICommand() = default;

    virtual void execute() = 0;
};

} // namespace systrace