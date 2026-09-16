#include "Dashboard.hpp"
#include <chrono>
#include <format>
#include <thread>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

namespace systrace {

Dashboard::Dashboard(std::shared_ptr<Statistics> stats,
                     pid_t pid,
                     std::string processName,
                     std::function<void()> stopCallback)
    : stats_(std::move(stats))
    , pid_(pid)
    , processName_(std::move(processName))
    , stopCallback_(std::move(stopCallback)) {}

void Dashboard::stop() {
    running_ = false;
}

void Dashboard::run() {
    running_ = true;
    auto screen = ftxui::ScreenInteractive::Fullscreen();

    auto renderer = ftxui::Renderer([this] {
        const TraceSnapshot snapshot = stats_->snapshot(pid_, processName_);
        const auto& calls = snapshot.topSyscalls;
        const uint64_t maxCount = calls.empty() ? 1 : calls[0].count;

        auto header = ftxui::hbox({
            ftxui::text(" SysTrace ") | ftxui::bold | ftxui::color(ftxui::Color::Cyan),
            ftxui::filler(),
            ftxui::text(" Linux System Call Monitor "),
        }) | ftxui::bgcolor(ftxui::Color::Blue);

        auto info = ftxui::hbox({
            ftxui::text(std::format(" PID: {}", snapshot.pid))
                | ftxui::color(ftxui::Color::Yellow),
            ftxui::text("  |  "),
            ftxui::text(std::format("Process: {}", snapshot.processName))
                | ftxui::color(ftxui::Color::Green),
            ftxui::text("  |  "),
            ftxui::text(std::format("Runtime: {:.1f}s", snapshot.runtimeSeconds))
                | ftxui::color(ftxui::Color::Cyan),
            ftxui::text("  |  "),
            ftxui::text(std::format("Total Calls: {}", snapshot.totalCalls))
                | ftxui::color(ftxui::Color::Magenta),
        });

        std::vector<ftxui::Element> bars;
        bars.push_back(ftxui::text(" Top System Calls:") | ftxui::bold);
        bars.push_back(ftxui::separator());

        for (const auto& [name, count] : calls) {
            const double ratio =
                maxCount > 0 ? static_cast<double>(count) / maxCount : 0.0;
            bars.push_back(ftxui::hbox({
                ftxui::text(std::format(" {:<16}", name))
                    | ftxui::color(ftxui::Color::Cyan),
                ftxui::gauge(ratio)
                    | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 40),
                ftxui::text(std::format("  {:>8}", count)),
            }));
        }

        auto footer = ftxui::hbox({
            ftxui::text(" [q] Quit") | ftxui::color(ftxui::Color::GrayLight),
            ftxui::text("  [s] Save JSON") | ftxui::color(ftxui::Color::GrayLight),
            ftxui::filler(),
        });

        return ftxui::vbox({
            header,
            ftxui::separator(),
            info,
            ftxui::separator(),
            ftxui::vbox(std::move(bars)),
            ftxui::filler(),
            ftxui::separator(),
            footer,
        }) | ftxui::border;
    });

    auto component = ftxui::CatchEvent(renderer, [this, &screen](ftxui::Event event) {
        if (event == ftxui::Event::Character('q') ||
            event == ftxui::Event::Character('Q')) {
            if (stopCallback_) stopCallback_();
            screen.ExitLoopClosure()();
            return true;
        }
        return false;
    });

    std::thread refreshThread([this, &screen] {
        while (running_) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            screen.PostEvent(ftxui::Event::Custom);
        }
    });

    screen.Loop(component);
    running_ = false;

    if (refreshThread.joinable()) refreshThread.join();
}

} // namespace systrace
