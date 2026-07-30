#include "App.h"
#include "presentation/view/MainView.h"
#include "presentation/view/CoffeeMug.h"

#include <chrono>

App::App(): screen_(ftxui::ScreenInteractive::Fullscreen()) {}

App::~App()
{
    refreshRunning_ = false;
    if (refreshThread_.joinable()) refreshThread_.join();
}

int App::run()
{
    MainView mainView;
    auto view = mainView.build();

    auto root = ftxui::CatchEvent(view, [&](ftxui::Event event) {
        if (event == ftxui::Event::Character('q')) {
            screen_.Exit();
            return true;
        }
        return false;
    });

    refreshRunning_ = true;
    refreshThread_ = std::thread([this] {
        // Poll faster than the animation advances so a frame is never missed due to thread-wake jitter landing on the same bucket twice.
        constexpr auto pollInterval = std::chrono::milliseconds(CoffeeMug::kFrameIntervalMs / 2);
        while (refreshRunning_) {
            std::this_thread::sleep_for(pollInterval);
            screen_.PostEvent(ftxui::Event::Custom);
        }
    });

    screen_.Loop(root);

    refreshRunning_ = false;
    if (refreshThread_.joinable()) refreshThread_.join();
    return 0;
}
