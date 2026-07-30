#include "MainView.h"
#include "Title.h"
#include "Dashboard.h"
#include "CoffeeMug.h"
#include "UserInputs.h"
#include <ftxui/screen/terminal.hpp>

using namespace ftxui;

namespace {
constexpr int kMugMinTerminalWidth = 208;
}

MainView::MainView()
    : intakeService_(repository_, config_), controller_(intakeService_)
{
}

MainView::~MainView() = default;

ftxui::Component MainView::build()
{
    auto title = Title::component();
    auto mug = CoffeeMug::component();
    auto dashboard = Dashboard(controller_).component;
    auto userInputs = UserInputs(controller_, config_).component;

    auto layout = Container::Vertical({
        title, mug, dashboard, userInputs
    });

    return Renderer(layout, [title, mug, dashboard, userInputs] {
        auto info = vbox({
            dashboard->Render() | flex_grow ,
            userInputs->Render() | size(HEIGHT, EQUAL, 10) | border,
        }) | size(WIDTH, EQUAL, 150);

        const bool showMug = Terminal::Size().dimx >= kMugMinTerminalWidth;
        auto contentRow = showMug
            ? hbox({
                  info,
                  filler(),
                  vbox({ mug->Render(), filler() }) | flex_shrink,
                  filler(),
              }) | flex
            : hbox({
                  info,
                  filler(),
              }) | flex;

        return vbox({
            hbox({
                title->Render() | flex_shrink,
                filler(),
            }),
            separator() | size(WIDTH, EQUAL, 147)
            , contentRow,
        }) | flex;
    });
}
