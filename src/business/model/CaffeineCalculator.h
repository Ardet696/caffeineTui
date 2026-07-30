#ifndef CAFFEINETUI_CAFFEINECALCULATOR_H
#define CAFFEINETUI_CAFFEINECALCULATOR_H

#include <vector>
#include "CaffeineIntake.h"

class CaffeineCalculator
{
public:
    static constexpr int kFirstHour = 7;
    static constexpr int kLastHour = 23;
    static constexpr int kHourCount = kLastHour - kFirstHour + 1;

    std::vector<double> hourlyLevelsMg(const std::vector<CaffeineIntake>& intakes) const;

    // One bar per weekday (Monday..Sunday): the median total mg consumed on that
    // weekday, taken across every recorded week in intakes.
    std::vector<double> weeklyMedianMgByWeekday(const std::vector<CaffeineIntake>& intakes) const;

private:
    double dailyTotalMg(const std::vector<CaffeineIntake>& dayIntakes) const;
    double caffeineContentMg(const CaffeineIntake& intake) const;

    // Remaining caffeine in the body hoursElapsed after a dose of doseMg.
    double decayedMg(double doseMg, double hoursElapsed) const;
};


#endif