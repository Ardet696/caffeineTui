#include "IntakeJsonMapper.h"
#include "BeverageName.h"
#include "business/model/DayBucketing.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <sstream>
#include <stdexcept>

namespace {

BeverageData dataFor(BeverageKind kind, std::uint8_t shotCount) {
    switch (kind) {
        case BeverageKind::Espresso:  return EspressoDetails{shotCount};
        case BeverageKind::Americano: return Americano{};
        case BeverageKind::Tea:       return Tea{};
        case BeverageKind::RedBull:   return RedBull{};
        case BeverageKind::Monster:   return Monster{};
    }
    return Americano{};
}

std::uint8_t shotCountOf(const CaffeineIntake& intake) {
    if (const auto* espresso = std::get_if<EspressoDetails>(&intake.data)) return espresso->count;
    return 1;
}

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

long long parseNumber(const std::string& s, std::size_t& i) {
    const std::size_t start = i;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) ++i;
    while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) ++i;
    return std::stoll(s.substr(start, i - start));
}

void writeIntakeObject(std::ostringstream& out, const CaffeineIntake& intake) {
    const auto kind = static_cast<BeverageKind>(intake.data.index());
    const auto epochSeconds = std::chrono::duration_cast<std::chrono::seconds>(
        intake.timestamp.time_since_epoch()).count();

    out << "{"
        << "\"beverage\":\"" << BeverageName::of(kind) << "\","
        << "\"shotCount\":" << static_cast<int>(shotCountOf(intake)) << ","
        << "\"volumeMl\":" << intake.volume_ml << ","
        << "\"timestampEpochSeconds\":" << epochSeconds
        << "}";
}

// Parses a single "[ {...}, {...} ]" intake array into `out`.
void parseIntakeArray(const std::string& json, std::size_t& i, std::vector<CaffeineIntake>& out) {
    skipWhitespace(json, i);
    if (i >= json.size() || json[i] != '[') return;
    ++i;

    while (true) {
        skipWhitespace(json, i);
        if (i >= json.size() || json[i] == ']') { if (i < json.size()) ++i; break; }
        if (json[i] == ',') { ++i; continue; }
        if (json[i] != '{') break;
        ++i;

        std::string beverageName = "Americano";
        std::uint8_t shotCount = 1;
        std::uint32_t volumeMl = 0;
        long long epochSeconds = 0;

        while (true) {
            skipWhitespace(json, i);
            if (i >= json.size() || json[i] == '}') { ++i; break; }
            if (json[i] == ',') { ++i; continue; }

            const std::string key = parseString(json, i);
            skipWhitespace(json, i);
            if (i < json.size() && json[i] == ':') ++i;
            skipWhitespace(json, i);

            if (key == "beverage") {
                beverageName = parseString(json, i);
            } else if (key == "shotCount") {
                shotCount = static_cast<std::uint8_t>(parseNumber(json, i));
            } else if (key == "volumeMl") {
                volumeMl = static_cast<std::uint32_t>(parseNumber(json, i));
            } else if (key == "timestampEpochSeconds") {
                epochSeconds = parseNumber(json, i);
            } else if (i < json.size() && json[i] == '"') {
                parseString(json, i); // skip unknown string field
            } else {
                parseNumber(json, i); // skip unknown numeric field
            }
        }

        CaffeineIntake intake;
        intake.data = dataFor(BeverageName::fromName(beverageName), shotCount);
        intake.volume_ml = volumeMl;
        intake.timestamp = std::chrono::system_clock::time_point(std::chrono::seconds(epochSeconds));
        out.push_back(intake);
    }
}

}

std::string IntakeJsonMapper::toJson(const std::vector<CaffeineIntake>& intakes) {
    const auto byDay = DayBucketing::groupByDay(intakes);

    std::ostringstream out;
    out << "{\n";
    std::size_t dayIndex = 0;
    for (const auto& [day, dayIntakes] : byDay) {
        out << "  \"" << day << "\": [\n";
        for (std::size_t i = 0; i < dayIntakes.size(); ++i) {
            out << "    ";
            writeIntakeObject(out, dayIntakes[i]);
            out << (i + 1 < dayIntakes.size() ? "," : "") << "\n";
        }
        out << "  ]" << (++dayIndex < byDay.size() ? "," : "") << "\n";
    }
    out << "}\n";
    return out.str();
}

std::vector<CaffeineIntake> IntakeJsonMapper::fromJson(const std::string& json) {
    std::vector<CaffeineIntake> intakes;
    std::size_t i = 0;
    skipWhitespace(json, i);
    if (i >= json.size() || json[i] != '{') return intakes;
    ++i;

    while (true) {
        skipWhitespace(json, i);
        if (i >= json.size() || json[i] == '}') break;
        if (json[i] == ',') { ++i; continue; }
        if (json[i] != '"') break;

        parseString(json, i); // day key, not otherwise trusted (timestamps carry the real moment)
        skipWhitespace(json, i);
        if (i < json.size() && json[i] == ':') ++i;

        parseIntakeArray(json, i, intakes);
    }

    std::sort(intakes.begin(), intakes.end(),
              [](const CaffeineIntake& a, const CaffeineIntake& b) { return a.timestamp < b.timestamp; });
    return intakes;
}
