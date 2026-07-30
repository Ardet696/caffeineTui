#ifndef CAFFEINETUI_CAFFEINESTATSCALCULATOR_H
#define CAFFEINETUI_CAFFEINESTATSCALCULATOR_H

#include <vector>
#include "CaffeineIntake.h"
#include "business/dto/DashboardSnapshot.h"

class CaffeineStatsCalculator
{
public:
    DashboardStats compute(const std::vector<CaffeineIntake>& intakes) const;

private:
    static DosageStatus statusFor(std::uint32_t todaysShots);
};

#endif
