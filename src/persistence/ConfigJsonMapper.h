#ifndef CAFFEINETUI_CONFIGJSONMAPPER_H
#define CAFFEINETUI_CONFIGJSONMAPPER_H

#include <array>
#include <string>
#include "business/interfaces/IConfigService.h"

struct ConfigSnapshot {
    std::array<bool, 5> visibleBeverages{true, true, true, true, true};
    TrackingPeriod trackingPeriod{TrackingPeriod::Daily};
};

// Hand-rolled, mirrors IntakeJsonMapper: fixed small schema, no JSON library.
class ConfigJsonMapper
{
public:
    static std::string toJson(const ConfigSnapshot& snapshot);
    static ConfigSnapshot fromJson(const std::string& json);
};

#endif
