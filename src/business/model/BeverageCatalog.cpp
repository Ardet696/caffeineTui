#include "BeverageCatalog.h"

BeverageCatalog::BeverageCatalog() {
    // Index-aligned with BeverageKind/BeverageData's variant, per intake
    options_ = {
        {BeverageKind::Espresso, "Espresso", true},
        {BeverageKind::Americano, "Americano", false},
        {BeverageKind::Tea, "Tea", false},
        {BeverageKind::RedBull, "Red Bull", false},
        {BeverageKind::Monster, "Monster", false},
    };
}

const std::vector<BeverageOption>& BeverageCatalog::options() const {
    return options_;
}

const BeverageOption& BeverageCatalog::optionFor(BeverageKind kind) const {
    return options_.at(static_cast<std::size_t>(kind));
}

BeverageData BeverageCatalog::buildData(BeverageKind kind, std::uint8_t shotCount) const {
    switch (kind) {
        case BeverageKind::Espresso:  return EspressoDetails{shotCount};
        case BeverageKind::Americano: return Americano{};
        case BeverageKind::Tea:       return Tea{};
        case BeverageKind::RedBull:   return RedBull{};
        case BeverageKind::Monster:   return Monster{};
    }
    return Americano{};
}
