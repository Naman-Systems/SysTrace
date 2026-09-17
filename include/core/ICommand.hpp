#pragma once

#include <string>

namespace systrace {

class ICommand {
public:
    virtual ~ICommand() = default;

    virtual void execute() = 0;
    virtual std::string name() const = 0;
    virtual bool canExecute() const { return true; }
};

} // namespace systrace
