#ifndef CAFFEINETUI_INTAKEJSONMAPPER_H
#define CAFFEINETUI_INTAKEJSONMAPPER_H

#include <string>
#include <vector>
#include "business/model/CaffeineIntake.h"

/*
 * Translates between CaffeineIntake and its JSON representation.
 * Kept separate from JsonIntakeRepository so the serialization format can be
 * tested, or swapped, without touching file I/O.
*/
class IntakeJsonMapper
{
public:
    static std::string toJson(const std::vector<CaffeineIntake>& intakes);
    static std::vector<CaffeineIntake> fromJson(const std::string& json);
};


#endif
