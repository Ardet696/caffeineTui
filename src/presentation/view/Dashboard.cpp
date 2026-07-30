#include "Dashboard.h"
#include "ChartComponent.h"
#include "../Palette.h"
#include "business/dto/DashboardSnapshot.h"
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>

using namespace ftxui;

namespace {

Color statusColor(DosageStatus status) {
    switch (status) {
        case DosageStatus::Clean:
        case DosageStatus::Normal:
            return Color::Green;
        case DosageStatus::High:
            return Color::Yellow;
        case DosageStatus::Ballistic:
            return Color::Red;
    }
    return Color::White;
}

std::string statusLabel(DosageStatus status) {
    switch (status) {
        case DosageStatus::Clean:     return "Clean";
        case DosageStatus::Normal:    return "Normal";
        case DosageStatus::High:      return "High";
        case DosageStatus::Ballistic: return "Ballistic";
    }
    return "";
}

}

Dashboard::Dashboard(IntakeController& controller)
    : controller(controller)
{
    component = Renderer([&controller] {
        auto title_el = hbox({
            text(" DASHBOARD ") | color(ftxui::Color::RGB(100,  65,  35)) | bold ,
        });

        const auto snapshot = controller.dashboardSnapshot();
        const auto& stats = snapshot.stats;

        auto chartContainer = hbox({
            ChartComponent::render(snapshot.chart),
        }) | xflex;

        auto dataContainer = hbox({
            vbox({
                text("All-time high") | dim,
                text(std::to_string(stats.allTimeHighEspressoShots) + " shots/day") | bold,
            }) | border | flex,
            vbox({
                text("Low-caffeine streak") | dim,
                text(std::to_string(stats.lowCaffeineStreakDays) + " days") | bold,
            }) | border | flex,
            vbox({
                text("Today's dosage") | dim,
                text(statusLabel(stats.todaysStatus) + " (" + std::to_string(stats.todaysEspressoShots) + " shots)")
                    | color(statusColor(stats.todaysStatus)) | bold,
            }) | border | flex,
        }) | size(HEIGHT, EQUAL, 5);

        return vbox({
            title_el,
            separator(),
            chartContainer,
            dataContainer,
        }) | flex;
    });
}
