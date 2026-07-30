#ifndef CAFFEINETUI_BEVERAGEOPTION_H
#define CAFFEINETUI_BEVERAGEOPTION_H

#include <string>
#include "business/model/CaffeineIntake.h"

// Everything the presentation layer needs to offer a beverage as a menu choice and drive its wizard steps.
struct BeverageOption {
    BeverageKind kind{};
    std::string label;
    bool requiresShotCount{};   // true only for Espresso today
};

#endif
