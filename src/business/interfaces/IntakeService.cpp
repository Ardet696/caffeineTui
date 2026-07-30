#include "IntakeService.h"
#include "business/model/DayBucketing.h"

#include <algorithm>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace {

std::string formatHourMinute(const std::chrono::system_clock::time_point& timestamp) {
    const auto time = std::chrono::system_clock::to_time_t(timestamp);
    const std::tm* local = std::localtime(&time);
    if (local == nullptr) return "";
    std::ostringstream oss;
    oss << std::put_time(local, "%H:%M");
    return oss.str();
}

std::string beverageLabel(const BeverageCatalog& catalog, const CaffeineIntake& intake) {
    const auto kind = static_cast<BeverageKind>(intake.data.index());
    const auto& option = catalog.optionFor(kind);
    if (const auto* espresso = std::get_if<EspressoDetails>(&intake.data)) {
        return option.label + " x" + std::to_string(espresso->count);
    }
    return option.label;
}

std::chrono::system_clock::time_point todayAt(int hour) {
    const auto now = std::chrono::system_clock::now();
    const auto nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm local = *std::localtime(&nowTime);
    local.tm_hour = hour;
    local.tm_min = 0;
    local.tm_sec = 0;
    return std::chrono::system_clock::from_time_t(std::mktime(&local));
}

std::vector<int> weeklyYAxisMarks(const std::vector<int>& bars) {
    int maxBar = 0;
    for (const int value : bars) maxBar = std::max(maxBar, value);
    constexpr int kStep = 50;
    const int top = std::max((maxBar / kStep + 1) * kStep, kStep * 4);
    return {top / 4, top / 2, top * 3 / 4, top};
}

}

IntakeService::IntakeService(IIntakeRepository& repository, IConfigService& config)
    : repository_(repository), config_(config), intakes_(repository_.loadAll()) {}

void IntakeService::recordIntake(const IntakeRequest& request) {
    if (request.hour < 0 || request.hour > 23) {
        notifications_.push("Hour must be between 0 and 23", NotificationLevel::Error);
        return;
    }
    if (request.kind == BeverageKind::Espresso && request.shotCount == 0) {
        notifications_.push("Espresso needs at least 1 shot", NotificationLevel::Error);
        return;
    }

    CaffeineIntake intake;
    intake.data = catalog_.buildData(request.kind, request.shotCount);
    intake.volume_ml = request.volumeMl;
    intake.timestamp = todayAt(request.hour);

    intakes_.push_back(intake);
    std::sort(intakes_.begin(), intakes_.end(),
              [](const CaffeineIntake& a, const CaffeineIntake& b) { return a.timestamp < b.timestamp; });
    repository_.saveAll(intakes_);

    notifications_.push("Recorded " + beverageLabel(catalog_, intake), NotificationLevel::Info);
}

std::size_t IntakeService::deleteIntakes(const std::vector<std::size_t>& indices) {
    std::vector<std::size_t> valid;
    for (auto i : indices) {
        if (i < intakes_.size() && DayBucketing::isToday(intakes_[i].timestamp)) {
            valid.push_back(i);
        }
    }
    if (valid.empty()) {
        notifications_.push("No valid intakes to delete", NotificationLevel::Error);
        return 0;
    }

    std::sort(valid.rbegin(), valid.rend());
    valid.erase(std::unique(valid.begin(), valid.end()), valid.end());
    for (auto i : valid) intakes_.erase(intakes_.begin() + static_cast<std::ptrdiff_t>(i));

    repository_.saveAll(intakes_);
    notifications_.push("Deleted " + std::to_string(valid.size()) + " intake(s)", NotificationLevel::Info);
    return valid.size();
}

void IntakeService::resetAllIntakes() {
    intakes_.clear();
    repository_.saveAll(intakes_);
    notifications_.push("All intake data cleared", NotificationLevel::Info);
}

void IntakeService::planNextIntake() {
    notifications_.push("Planning is not implemented yet", NotificationLevel::Error);
}

DashboardSnapshot IntakeService::dashboardSnapshot() const {
    DashboardSnapshot snapshot;

    std::vector<CaffeineIntake> visibleToday;
    for (const auto& intake : intakes_) {
        if (!DayBucketing::isToday(intake.timestamp)) continue;
        const auto kind = static_cast<BeverageKind>(intake.data.index());
        if (!config_.isBeverageVisible(kind)) continue;
        visibleToday.push_back(intake);
    }

    if (config_.getTrackingPeriod() == TrackingPeriod::Weekly) {
        std::vector<CaffeineIntake> visibleAll;
        visibleAll.reserve(intakes_.size());
        for (const auto& intake : intakes_) {
            const auto kind = static_cast<BeverageKind>(intake.data.index());
            if (!config_.isBeverageVisible(kind)) continue;
            visibleAll.push_back(intake);
        }

        const auto medians = calculator_.weeklyMedianMgByWeekday(visibleAll);
        snapshot.chart.bars.reserve(medians.size());
        for (const double mg : medians) {
            snapshot.chart.bars.push_back(static_cast<int>(std::lround(mg)));
        }
        snapshot.chart.xAxisLabels = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
        snapshot.chart.yAxisMarks = weeklyYAxisMarks(snapshot.chart.bars);
    } else {
        const auto levels = calculator_.hourlyLevelsMg(visibleToday);
        snapshot.chart.bars.reserve(levels.size());
        for (const double mg : levels) {
            snapshot.chart.bars.push_back(static_cast<int>(std::lround(mg)));
        }
        snapshot.chart.yAxisMarks = {60, 80, 100, 150, 200, 400};
        snapshot.chart.xAxisLabels = {"7 am", "12 pm", "6 pm", "11 pm"};
    }

    for (std::size_t i = 0; i < intakes_.size(); ++i) {
        const auto& intake = intakes_[i];
        if (!DayBucketing::isToday(intake.timestamp)) continue;
        const auto kind = static_cast<BeverageKind>(intake.data.index());
        if (!config_.isBeverageVisible(kind)) continue;
        snapshot.recentIntakes.push_back(IntakeRow{
            i,
            beverageLabel(catalog_, intake),
            formatHourMinute(intake.timestamp),
            intake.volume_ml,
        });
    }

    snapshot.stats = statsCalculator_.compute(intakes_);

    return snapshot;
}

const std::vector<BeverageOption>& IntakeService::availableBeverages() const {
    return catalog_.options();
}

NotificationBus& IntakeService::notifications() {
    return notifications_;
}
