#ifndef CAFFEINETUI_BEVERAGENAME_H
#define CAFFEINETUI_BEVERAGENAME_H

#include <string>
#include <string_view>
#include "business/model/CaffeineIntake.h"

namespace BeverageName {

std::string_view of(BeverageKind kind);
BeverageKind fromName(const std::string& name);

}

#endif
