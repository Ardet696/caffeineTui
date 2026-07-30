#ifndef CAFFEINETUI_IINTAKESERVICE_H
#define CAFFEINETUI_IINTAKESERVICE_H

#include <vector>
#include "business/dto/DashboardSnapshot.h"
#include "business/dto/BeverageOption.h"
#include "business/dto/IntakeRequest.h"
#include "business/event/NotificationBus.h"

class IIntakeService {
public:
    virtual ~IIntakeService() = default;

    virtual void recordIntake(const IntakeRequest& request) = 0;
    virtual std::size_t deleteIntakes(const std::vector<std::size_t>& indices) = 0;
    virtual void resetAllIntakes() = 0;
    virtual void planNextIntake() = 0;


    virtual DashboardSnapshot dashboardSnapshot() const = 0;
    virtual const std::vector<BeverageOption>& availableBeverages() const = 0;

    virtual NotificationBus& notifications() = 0;
};

#endif
