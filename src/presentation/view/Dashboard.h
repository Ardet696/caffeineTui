#ifndef CAFFEINETUI_DASHBOARD_H
#define CAFFEINETUI_DASHBOARD_H
#include "ftxui/component/component_base.hpp"
#include "presentation/controller/IntakeController.h"


class Dashboard
{
public:
    Dashboard(IntakeController& controller);
    ftxui::Component component;

private:
    IntakeController& controller;
};


#endif
