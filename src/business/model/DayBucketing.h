#ifndef CAFFEINETUI_DAYBUCKETING_H
#define CAFFEINETUI_DAYBUCKETING_H

#include <chrono>
#include <cstdint>
#include <ctime>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "CaffeineIntake.h"

namespace DayBucketing {

inline std::string dayKey(const std::chrono::system_clock::time_point& timestamp) {
    const auto time = std::chrono::system_clock::to_time_t(timestamp);
    const std::tm* local = std::localtime(&time);
    if (local == nullptr) return "";
    std::ostringstream oss;
    oss << std::put_time(local, "%Y-%m-%d");
    return oss.str();
}

inline std::string todayKey() {
    return dayKey(std::chrono::system_clock::now());
}

inline bool isToday(const std::chrono::system_clock::time_point& timestamp) {
    return dayKey(timestamp) == todayKey();
}

inline std::map<std::string, std::vector<CaffeineIntake>> groupByDay(
    const std::vector<CaffeineIntake>& intakes) {
    std::map<std::string, std::vector<CaffeineIntake>> byDay;
    for (const auto& intake : intakes) {
        byDay[dayKey(intake.timestamp)].push_back(intake);
    }
    return byDay;
}

inline std::uint32_t totalEspressoShots(const std::vector<CaffeineIntake>& intakes) {
    std::uint32_t total = 0;
    for (const auto& intake : intakes) {
        if (const auto* espresso = std::get_if<EspressoDetails>(&intake.data)) {
            total += espresso->count;
        }
    }
    return total;
}

}

#endif
