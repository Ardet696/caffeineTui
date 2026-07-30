#ifndef CAFFEINETUI_MAINVIEW_H
#define CAFFEINETUI_MAINVIEW_H
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include "presentation/controller/IntakeController.h"
#include "persistence/JsonConfigService.h"
#include "persistence/json/JsonIntakeRepository.h"
#include "business/interfaces/IntakeService.h"

class MainView
{
public:
    MainView();
    ~MainView();

    ftxui::Component build();

private:
    JsonIntakeRepository repository_;
    JsonConfigService config_;
    IntakeService intakeService_;
    IntakeController controller_;
};


#endif //CAFFEINETUI_MAINVIEW_H
