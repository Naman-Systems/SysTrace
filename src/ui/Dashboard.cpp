#include "ui/Dashboard.hpp"

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <algorithm>
#include <chrono>
#include <thread>

using namespace ftxui;

namespace systrace {

Dashboard::Dashboard(
    std::function<TraceSnapshot()> snapshotProvider,
    std::function<void()> stopCallback
)
    : snapshotProvider_(std::move(snapshotProvider)),
      stopCallback_(std::move(stopCallback)) {
}

void Dashboard::run() {

    auto screen = ScreenInteractive::Fullscreen();

    auto component = Renderer([&] {

        const TraceSnapshot snapshot =
            snapshotProvider_();

        Elements rows;

        rows.push_back(
            hbox({
                text(" PID: " +
                     std::to_string(snapshot.pid)),
                separator(),
                text(" Process: " +
                     snapshot.process_name),
                separator(),
                text(" Runtime: " +
                     std::to_string(
                         snapshot.runtime_seconds
                     ).substr(0, 6) +
                     "s"),
                separator(),
                text(" Calls: " +
                     std::to_string(
                         snapshot.total_calls))
            })
            | border
        );

        rows.push_back(
            text("Top System Calls")
            | bold
        );

        const std::size_t limit =
            std::min<std::size_t>(
                10,
                snapshot.syscalls.size()
            );

        std::uint64_t maxCount = 1;

        if (limit > 0) {
            maxCount =
                snapshot.syscalls.front().count;
        }

        for (std::size_t i = 0; i < limit; ++i) {

            const auto& syscall =
                snapshot.syscalls[i];

            const int barLength =
                static_cast<int>(
                    35.0 *
                    static_cast<double>(
                        syscall.count
                    ) /
                    static_cast<double>(
                        maxCount
                    )
                );

            rows.push_back(
                hbox({
                    text(
                        syscall.name
                    ) | size(WIDTH, EQUAL, 18),

                    text(" "),

                    text(
                        std::string(
                            std::max(1, barLength),
                            '#'
                        )
                    ),

                    text(" "),

                    text(
                        std::to_string(
                            syscall.count
                        )
                    )
                })
            );
        }

        rows.push_back(
            separator()
        );

        rows.push_back(
            text("[q] Quit")
        );

        return vbox(std::move(rows))
            | border
            | center;
    });

    component = CatchEvent(
        component,
        [&](const Event& event) {

            if (
                event == Event::Character("q") ||
                event == Event::Character("Q")
            ) {

                running_ = false;

                if (stopCallback_) {
                    stopCallback_();
                }

                screen.ExitLoopClosure()();

                return true;
            }

            return false;
        }
    );

    std::thread refresher(
        [&screen, this] {

            while (running_) {

                std::this_thread::sleep_for(
                    std::chrono::milliseconds(500)
                );

                if (!running_) {
                    break;
                }

                screen.PostEvent(
                    Event::Custom
                );
            }
        }
    );

    screen.Loop(component);

    running_ = false;

    if (refresher.joinable()) {
        refresher.join();
    }
}

} // namespace systrace