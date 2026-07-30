#include "BeverageName.h"

#include <array>
#include <stdexcept>

namespace {
constexpr std::array<std::string_view, 5> kBeverageNames = {
    "Espresso", "Americano", "Tea", "RedBull", "Monster",
};
}

std::string_view BeverageName::of(BeverageKind kind) {
    return kBeverageNames[static_cast<std::size_t>(kind)];
}

BeverageKind BeverageName::fromName(const std::string& name) {
    for (std::size_t i = 0; i < kBeverageNames.size(); ++i) {
        if (kBeverageNames[i] == name) return static_cast<BeverageKind>(i);
    }
    throw std::invalid_argument("Unknown beverage name: " + name);
}
