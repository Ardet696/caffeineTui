#ifndef CAFFEINETUI_ICONFIGSERVICE_H
#define CAFFEINETUI_ICONFIGSERVICE_H

#include "business/model/CaffeineIntake.h"

enum class TrackingPeriod {
    Daily,
    Weekly,
};

class IConfigService {
public:
    virtual ~IConfigService() = default;

    virtual bool isBeverageVisible(BeverageKind kind) const = 0;
    virtual void setBeverageVisible(BeverageKind kind, bool visible) = 0;

    virtual TrackingPeriod getTrackingPeriod() const = 0;
    virtual void setTrackingPeriod(TrackingPeriod period) = 0;
};

#endif
