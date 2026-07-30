#ifndef CAFFEINETUI_DASHBOARDSNAPSHOT_H
#define CAFFEINETUI_DASHBOARDSNAPSHOT_H

#include <cstdint>
#include <vector>
#include "ChartData.h"
#include "IntakeRow.h"

enum class DosageStatus { Clean, Normal, High, Ballistic };

// Presentation-ready stats: thresholds and day-grouping are already resolved business-side.
struct DashboardStats {
    std::uint32_t allTimeHighEspressoShots{0};
    std::uint32_t lowCaffeineStreakDays{0};
    std::uint32_t todaysEspressoShots{0};
    DosageStatus todaysStatus{DosageStatus::Clean};
};

struct DashboardSnapshot {
    ChartData chart;
    std::vector<IntakeRow> recentIntakes;
    DashboardStats stats;
};

#endif
