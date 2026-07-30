#include "CaffeineCalculator.h"
#include "DayBucketing.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <ctime>

namespace {
constexpr double kHalfLifeHours = 5.0;

int weekdayIndex(const std::chrono::system_clock::time_point& timestamp) {
    const auto time = std::chrono::system_clock::to_time_t(timestamp);
    const std::tm* local = std::localtime(&time);
    if (local == nullptr) return 0;
    return (local->tm_wday + 6) % 7; // Monday = 0 ... Sunday = 6
}

double median(std::vector<double> values) {
    if (values.empty()) return 0.0;
    std::sort(values.begin(), values.end());
    const std::size_t mid = values.size() / 2;
    if (values.size() % 2 == 0) return (values[mid - 1] + values[mid]) / 2.0;
    return values[mid];
}
}

std::vector<double> CaffeineCalculator::hourlyLevelsMg(const std::vector<CaffeineIntake>& intakes) const {
    std::vector<double> levels(static_cast<std::size_t>(kHourCount), 0.0);

    for (const auto& intake : intakes) {
        const auto doseTime = std::chrono::system_clock::to_time_t(intake.timestamp);
        const std::tm* local = std::localtime(&doseTime);
        if (local == nullptr) continue;

        const double doseHour = local->tm_hour + local->tm_min / 60.0;
        const double doseMg = caffeineContentMg(intake);

        for (int hour = kFirstHour; hour <= kLastHour; ++hour) {
            const double hoursElapsed = hour - doseHour;
            if (hoursElapsed < 0) continue;
            levels[static_cast<std::size_t>(hour - kFirstHour)] += decayedMg(doseMg, hoursElapsed);
        }
    }

    return levels;
}

std::vector<double> CaffeineCalculator::weeklyMedianMgByWeekday(const std::vector<CaffeineIntake>& intakes) const {
    std::array<std::vector<double>, 7> perWeekday;

    const auto byDay = DayBucketing::groupByDay(intakes);
    for (const auto& [day, dayIntakes] : byDay) {
        (void)day;
        if (dayIntakes.empty()) continue;
        const int weekday = weekdayIndex(dayIntakes.front().timestamp);
        perWeekday[static_cast<std::size_t>(weekday)].push_back(dailyTotalMg(dayIntakes));
    }

    std::vector<double> result(7, 0.0);
    for (std::size_t i = 0; i < 7; ++i) result[i] = median(perWeekday[i]);
    return result;
}

double CaffeineCalculator::dailyTotalMg(const std::vector<CaffeineIntake>& dayIntakes) const {
    double total = 0.0;
    for (const auto& intake : dayIntakes) total += caffeineContentMg(intake);
    return total;
}

double CaffeineCalculator::caffeineContentMg(const CaffeineIntake& intake) const {
    // volume_ml stands in for caffeine mg until per-beverage content (mg per ml, mg per shot, etc.) is modeled.
    return static_cast<double>(intake.volume_ml);
}

double CaffeineCalculator::decayedMg(double doseMg, double hoursElapsed) const {
    if (hoursElapsed < 0) return 0.0;
    return doseMg * std::pow(0.5, hoursElapsed / kHalfLifeHours);
}
