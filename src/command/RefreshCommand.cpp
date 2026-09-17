#include "command/RefreshCommand.hpp"

namespace systrace {

RefreshCommand::RefreshCommand(
    std::function<void()> callback
)
    : callback_(std::move(callback)) {
}

void RefreshCommand::execute() {

    if (callback_) {
        callback_();
    }
}

} // namespace systrace