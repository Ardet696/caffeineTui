#ifndef CAFFEINETUI_INTAKECONTROLLER_H
#define CAFFEINETUI_INTAKECONTROLLER_H

#include <cstddef>
#include <vector>
#include "business/interfaces/IIntakeService.h"
#include "business/dto/DashboardSnapshot.h"
#include "business/dto/BeverageOption.h"
#include "business/dto/IntakeRequest.h"
#include "business/event/NotificationBus.h"

// GRASP Controller: the single entry point views use to change or query
// state. Pure delegation - all business rules and digestion live behind
// IIntakeService. This class must never grow computation of its own; if it
// starts to, that logic belongs in IntakeService instead.
class IntakeController
{
public:
    IntakeController(IIntakeService& service);

    void addIntake(const IntakeRequest& request);
    std::size_t deleteIntakes(const std::vector<std::size_t>& indices);
    void resetAllIntakes();
    void planNextIntake();

    DashboardSnapshot dashboardSnapshot() const;
    const std::vector<BeverageOption>& availableBeverages() const;
    NotificationBus& notifications();

private:
    IIntakeService& service_;
};


#endif
