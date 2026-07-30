#ifndef CAFFEINE_TUI_APP_H
#define CAFFEINE_TUI_APP_H

#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/component/component.hpp>
#include <atomic>
#include <thread>

class App
{
public:
    App();
    ~App();
    App(const App&) = delete;
    App& operator=(const App&) = delete;
    App(App&&) = delete;
    App& operator=(App&&) = delete;

    int run();
private:
    ftxui::ScreenInteractive screen_;
    std::atomic<bool> refreshRunning_{false};
    std::thread refreshThread_;
};
#endif
