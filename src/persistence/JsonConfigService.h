#ifndef CAFFEINETUI_JSONCONFIGSERVICE_H
#define CAFFEINETUI_JSONCONFIGSERVICE_H

#include <string>
#include "business/interfaces/IConfigService.h"
#include "ConfigJsonMapper.h"

#ifndef CAFFEINETUI_DATA_DIR
#define CAFFEINETUI_DATA_DIR "."
#endif

/*
 * Persists settings to a JSON file via ConfigJsonMapper. Collapses JsonIntakeRepository's file-I/O-plus-mapper pattern with the service
*  itself, since settings are a single small blob with no repository-worthy
*  querying on top the way the growing intake list has.
 */
class JsonConfigService : public IConfigService
{
public:
    explicit JsonConfigService(std::string path = CAFFEINETUI_DATA_DIR "/settings.json");

    bool isBeverageVisible(BeverageKind kind) const override;
    void setBeverageVisible(BeverageKind kind, bool visible) override;

    TrackingPeriod getTrackingPeriod() const override;
    void setTrackingPeriod(TrackingPeriod period) override;

private:
    void save() const;

    std::string path_;
    ConfigSnapshot snapshot_;
};

#endif
