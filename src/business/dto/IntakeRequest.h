#ifndef CAFFEINETUI_INTAKEREQUEST_H
#define CAFFEINETUI_INTAKEREQUEST_H

#include <cstdint>
#include "business/model/CaffeineIntake.h"

struct IntakeRequest {
    BeverageKind kind{};
    std::uint8_t shotCount{1};   // only meaningful when kind == Espresso
    std::uint32_t volumeMl{};
    int hour{};                  // 0..23, validated by the service
};

#endif
