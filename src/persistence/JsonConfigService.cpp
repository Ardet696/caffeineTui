#include "JsonConfigService.h"

#include <fstream>
#include <sstream>

JsonConfigService::JsonConfigService(std::string path) : path_(std::move(path)) {
    std::ifstream file(path_);
    if (!file) return;
    std::ostringstream buffer;
    buffer << file.rdbuf();
    if (!buffer.str().empty()) snapshot_ = ConfigJsonMapper::fromJson(buffer.str());
}

void JsonConfigService::save() const {
    std::ofstream file(path_, std::ios::trunc);
    if (!file) return;
    file << ConfigJsonMapper::toJson(snapshot_);
}

bool JsonConfigService::isBeverageVisible(BeverageKind kind) const {
    return snapshot_.visibleBeverages[static_cast<std::size_t>(kind)];
}

void JsonConfigService::setBeverageVisible(BeverageKind kind, bool visible) {
    snapshot_.visibleBeverages[static_cast<std::size_t>(kind)] = visible;
    save();
}

TrackingPeriod JsonConfigService::getTrackingPeriod() const {
    return snapshot_.trackingPeriod;
}

void JsonConfigService::setTrackingPeriod(TrackingPeriod period) {
    snapshot_.trackingPeriod = period;
    save();
}
