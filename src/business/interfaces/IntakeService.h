#ifndef CAFFEINETUI_INTAKESERVICE_H
#define CAFFEINETUI_INTAKESERVICE_H

#include <vector>
#include "IIntakeService.h"
#include "business/interfaces/IConfigService.h"
#include "business/repository/IIntakeRepository.h"
#include "business/model/CaffeineCalculator.h"
#include "business/model/CaffeineStatsCalculator.h"
#include "business/model/BeverageCatalog.h"


class IntakeService : public IIntakeService {
public:
    IntakeService(IIntakeRepository& repository, IConfigService& config);

    void recordIntake(const IntakeRequest& request) override;
    std::size_t deleteIntakes(const std::vector<std::size_t>& indices) override;
    void resetAllIntakes() override;
    void planNextIntake() override;

    DashboardSnapshot dashboardSnapshot() const override;
    const std::vector<BeverageOption>& availableBeverages() const override;

    NotificationBus& notifications() override;

private:
    IIntakeRepository& repository_;
    IConfigService& config_;
    std::vector<CaffeineIntake> intakes_;
    CaffeineCalculator calculator_;
    CaffeineStatsCalculator statsCalculator_;
    BeverageCatalog catalog_;
    NotificationBus notifications_;
};

#endif
