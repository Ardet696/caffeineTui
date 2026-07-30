#ifndef CAFFEINETUI_CHARTCOMPONENT_H
#define CAFFEINETUI_CHARTCOMPONENT_H
#include <string>
#include <vector>
#include <ftxui/dom/elements.hpp>
#include "business/dto/ChartData.h"

class ChartComponent
{
public:
    static constexpr int kDefaultPlotHeight = 22;

    static ftxui::Element render(const ChartData& data, int plotHeight = kDefaultPlotHeight);
};


#endif
