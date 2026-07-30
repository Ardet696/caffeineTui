#ifndef CAFFEINETUI_USERINPUTS_H
#define CAFFEINETUI_USERINPUTS_H
#include "ftxui/component/component_base.hpp"
#include "presentation/controller/IntakeController.h"
#include "business/interfaces/IConfigService.h"
#include "business/dto/IntakeRequest.h"

class UserInputs
{
public:
    UserInputs(IntakeController& controller, IConfigService& config);
    ftxui::Component component;
private:
    IntakeController& controller;
    IConfigService& config;
    IntakeRequest pendingIntake;
};


#endif //CAFFEINETUI_USERINPUTS_H
