#ifndef CAFFEINETUI_CHARTDATA_H
#define CAFFEINETUI_CHARTDATA_H

#include <string>
#include <vector>

// View-facing snapshot for the dashboard chart: bar heights plus the axis labels they should be plotted against.
struct ChartData {
    std::vector<int> bars;
    std::vector<int> yAxisMarks;
    std::vector<std::string> xAxisLabels;
};

#endif
