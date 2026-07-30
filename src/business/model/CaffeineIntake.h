#ifndef CAFFEINETUI_CAFFEINEINTAKE_H
#define CAFFEINETUI_CAFFEINEINTAKE_H

#include <chrono>
#include <variant>
#include <cstdint>

struct EspressoDetails {
    uint8_t count{1};
};

// Types with no special attributes beyond volume
struct Americano {};
struct Tea {};
struct RedBull {};
struct Monster {};

// Variant holding distinct beverage properties
using BeverageData = std::variant<
    EspressoDetails,
    Americano,
    Tea,
    RedBull,
    Monster
>;

// Index-aligned with BeverageData so BeverageKind(data.index()) is always valid.
// Used wherever a beverage needs to be named without holding its data (menus, config keys).
enum class BeverageKind : uint8_t {
    Espresso = 0,
    Americano = 1,
    Tea = 2,
    RedBull = 3,
    Monster = 4,
};

struct CaffeineIntake {
    BeverageData data;                                  // Discriminator + max union size
    uint32_t volume_ml{0};                              // Unsigned 32-bit volume
    std::chrono::system_clock::time_point timestamp;    // Robust time point
};

#endif
