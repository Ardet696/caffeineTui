#include "ConfigJsonMapper.h"
#include "BeverageName.h"

#include <cctype>
#include <sstream>

namespace {

void skipWhitespace(const std::string& s, std::size_t& i) {
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
}

std::string parseString(const std::string& s, std::size_t& i) {
    ++i; // opening quote
    std::string out;
    while (i < s.size() && s[i] != '"') out += s[i++];
    if (i < s.size()) ++i; // closing quote
    return out;
}

bool parseBool(const std::string& s, std::size_t& i) {
    if (s.compare(i, 4, "true") == 0) { i += 4; return true; }
    if (s.compare(i, 5, "false") == 0) { i += 5; return false; }
    return false;
}

}

std::string ConfigJsonMapper::toJson(const ConfigSnapshot& snapshot) {
    std::ostringstream out;
    out << "{\n";
    out << "  \"trackingPeriod\":\""
        << (snapshot.trackingPeriod == TrackingPeriod::Daily ? "Daily" : "Weekly")
        << "\",\n";
    out << "  \"visibleBeverages\":{\n";
    for (std::size_t i = 0; i < snapshot.visibleBeverages.size(); ++i) {
        const auto kind = static_cast<BeverageKind>(i);
        out << "    \"" << BeverageName::of(kind) << "\":"
            << (snapshot.visibleBeverages[i] ? "true" : "false")
            << (i + 1 < snapshot.visibleBeverages.size() ? "," : "") << "\n";
    }
    out << "  }\n";
    out << "}\n";
    return out.str();
}

ConfigSnapshot ConfigJsonMapper::fromJson(const std::string& json) {
    ConfigSnapshot snapshot;
    std::size_t i = 0;
    skipWhitespace(json, i);
    if (i >= json.size() || json[i] != '{') return snapshot;
    ++i;

    while (true) {
        skipWhitespace(json, i);
        if (i >= json.size() || json[i] == '}') { ++i; break; }
        if (json[i] == ',') { ++i; continue; }

        const std::string key = parseString(json, i);
        skipWhitespace(json, i);
        if (i < json.size() && json[i] == ':') ++i;
        skipWhitespace(json, i);

        if (key == "trackingPeriod") {
            const std::string value = parseString(json, i);
            snapshot.trackingPeriod = (value == "Weekly") ? TrackingPeriod::Weekly : TrackingPeriod::Daily;
        } else if (key == "visibleBeverages") {
            if (i < json.size() && json[i] == '{') ++i;
            while (true) {
                skipWhitespace(json, i);
                if (i >= json.size() || json[i] == '}') { ++i; break; }
                if (json[i] == ',') { ++i; continue; }

                const std::string beverageName = parseString(json, i);
                skipWhitespace(json, i);
                if (i < json.size() && json[i] == ':') ++i;
                skipWhitespace(json, i);
                const bool visible = parseBool(json, i);

                try {
                    const auto kind = BeverageName::fromName(beverageName);
                    snapshot.visibleBeverages[static_cast<std::size_t>(kind)] = visible;
                } catch (const std::invalid_argument&) {
                    // unknown beverage name, ignore
                }
            }
        }
    }

    return snapshot;
}
