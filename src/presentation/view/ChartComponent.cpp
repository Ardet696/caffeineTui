#include "ChartComponent.h"

#include <algorithm>
#include <cmath>

using namespace ftxui;

namespace {

Element renderBar(int value, int maxValue, int plotHeight)
{
    const int clamped = std::clamp(value, 0, maxValue);
    const int filled = maxValue == 0 ? 0: std::clamp(static_cast<int>(std::lround(static_cast<double>(clamped) / maxValue * plotHeight)), 0, plotHeight);

    Elements column;
    column.reserve(static_cast<std::size_t>(plotHeight));
    for (int row = 0; row < plotHeight - filled; ++row) column.push_back(text(""));
    for (int row = 0; row < filled; ++row) column.push_back(text("") | bgcolor(ftxui::Color::RGB(200, 170, 135)));
    return vbox(std::move(column)) | xflex;
}
constexpr int kYAxisWidth = 8;

std::string padLabel(const std::string& label, int width)
{
    if (static_cast<int>(label.size()) >= width) return label;
    return label + std::string(static_cast<std::size_t>(width) - label.size(), ' ');
}

Element renderSpreadRow(const std::vector<std::string>& labels)
{
    Elements row;
    row.reserve(labels.size() * 2 + 1);
    // Lines up with the plot column: y axis label width + 1 for the separator.
    row.push_back(text(std::string(static_cast<std::size_t>(kYAxisWidth) + 1, ' ')));
    for (const auto& label : labels) {
        if (row.size() > 1) row.push_back(filler());
        row.push_back(text(label));
    }
    return hbox(std::move(row));
}

Element renderYAxis(const std::vector<int>& marks, int plotHeight)
{
    Elements column;
    column.reserve(marks.size() * 2);
    for (auto it = marks.rbegin(); it != marks.rend(); ++it) {
        if (!column.empty()) column.push_back(filler());
        column.push_back(text(padLabel(std::to_string(*it) + " mg", kYAxisWidth)));
    }
    return vbox(std::move(column)) | size(HEIGHT, EQUAL, plotHeight);
}

}

Element ChartComponent::render(const ChartData& data, int plotHeight)
{
    int maxValue = data.yAxisMarks.empty() ? 0 : data.yAxisMarks.back();
    if (!data.bars.empty()) {
        maxValue = std::max(maxValue, *std::max_element(data.bars.begin(), data.bars.end()));
    }
    maxValue = std::max(maxValue, 1);

    Elements bars;
    bars.reserve(data.bars.size() * 2);
    for (const int value : data.bars) {
        if (!bars.empty()) bars.push_back(text(" "));
        bars.push_back(renderBar(value, maxValue, plotHeight));
    }

    // Both sides of this row are locked to the same fixed height, so they
    // can never drift apart regardless of how much extra space container hands down.
    auto plot = hbox(std::move(bars)) | size(HEIGHT, EQUAL, plotHeight) | xflex;
    auto yAxis = renderYAxis(data.yAxisMarks, plotHeight);
    auto barsRow = hbox({ yAxis, separator(), plot });

    // A standalone row below barsRow (not nested inside it), so its height is never contended with yAxis/plot for the same box.
    auto xAxisRow = renderSpreadRow(data.xAxisLabels);

    return vbox({
        barsRow,
        text(""),
        xAxisRow,
    })  | xflex;
}
