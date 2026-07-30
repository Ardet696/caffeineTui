#ifndef CAFFEINETUI_TITLE_H
#define CAFFEINETUI_TITLE_H

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

class Title
{
public:
    static ftxui::Component component();
private:
    static ftxui::Element render_title();
};

#endif
