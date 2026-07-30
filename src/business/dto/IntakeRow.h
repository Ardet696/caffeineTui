#ifndef CAFFEINETUI_INTAKEROW_H
#define CAFFEINETUI_INTAKEROW_H

#include <cstddef>
#include <cstdint>
#include <string>

// One digested intake entry, ready to render as is. Replaces passing raw CaffeineIntake (and its BeverageData variant) across the presentation boundary.
struct IntakeRow {
    std::size_t index{};
    std::string beverageLabel;
    std::string formattedTime;
    std::uint32_t volumeMl{};
};

#endif
