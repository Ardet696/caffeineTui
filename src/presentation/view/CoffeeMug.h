#ifndef CAFFEINETUI_COFFEEMUG_H
#define CAFFEINETUI_COFFEEMUG_H

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
class CoffeeMug
{
public:
    static constexpr int kFrameIntervalMs = 750;

    static ftxui::Component component();

private:
    static ftxui::Element render();
};

#endif
