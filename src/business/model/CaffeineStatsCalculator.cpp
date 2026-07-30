#include "CaffeineStatsCalculator.h"
#include "DayBucketing.h"

#include <chrono>

namespace {
constexpr int kMaxStreakLookbackDays = 3650;
}

DashboardStats CaffeineStatsCalculator::compute(const std::vector<CaffeineIntake>& intakes) const {
    DashboardStats stats;
    const auto byDay = DayBucketing::groupByDay(intakes);

    for (const auto& [day, dayIntakes] : byDay) {
        (void)day;
        const auto shots = DayBucketing::totalEspressoShots(dayIntakes);
        if (shots > stats.allTimeHighEspressoShots) stats.allTimeHighEspressoShots = shots;
    }

    // No record days qualify as no caff, but only within the range we actually have data for.
    if (!byDay.empty()) {
        const auto& earliestDay = byDay.begin()->first;
        auto cursor = std::chrono::system_clock::now();
        for (int i = 0; i < kMaxStreakLookbackDays; ++i) {
            const auto key = DayBucketing::dayKey(cursor);
            if (key < earliestDay) break;
            const auto it = byDay.find(key);
            const auto shots = (it != byDay.end()) ? DayBucketing::totalEspressoShots(it->second) : 0;
            if (shots > 1) break;
            ++stats.lowCaffeineStreakDays;
            cursor -= std::chrono::hours(24);
        }
    }

    const auto todayIt = byDay.find(DayBucketing::todayKey());
    stats.todaysEspressoShots = (todayIt != byDay.end())
        ? DayBucketing::totalEspressoShots(todayIt->second)
        : 0;
    stats.todaysStatus = statusFor(stats.todaysEspressoShots);

    return stats;
}

DosageStatus CaffeineStatsCalculator::statusFor(std::uint32_t todaysShots) {
    if (todaysShots == 0) return DosageStatus::Clean;
    if (todaysShots == 1) return DosageStatus::Normal;
    if (todaysShots == 2) return DosageStatus::High;
    return DosageStatus::Ballistic;
}
