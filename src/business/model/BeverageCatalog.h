#ifndef CAFFEINETUI_BEVERAGECATALOG_H
#define CAFFEINETUI_BEVERAGECATALOG_H

#include <cstdint>
#include <vector>
#include "business/dto/BeverageOption.h"
#include "CaffeineIntake.h"
// GRASP compliant.
class BeverageCatalog {
public:
    BeverageCatalog();

    const std::vector<BeverageOption>& options() const;
    const BeverageOption& optionFor(BeverageKind kind) const;

    // Maps a selected kind (+ shot count, where relevant) to the matching BeverageData alternative.
    BeverageData buildData(BeverageKind kind, std::uint8_t shotCount) const;

private:
    std::vector<BeverageOption> options_;
};

#endif
