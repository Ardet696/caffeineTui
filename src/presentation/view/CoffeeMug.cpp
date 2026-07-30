#include "CoffeeMug.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <string>
#include <string_view>
#include <unordered_map>

using namespace ftxui;
namespace {

using namespace std::string_view_literals;

constexpr int kWidth = 28;
constexpr std::array<std::string_view, 19> kBody = {
    "..........abbabbab.........."sv,
    ".......bbbcccacccabbb......."sv,
    ".....bcdddeeeeeeeeeddcb....."sv,
    ".....ccdeebbbbbbfffeedc....."sv,
    ".....ccbggggggffbfbfbcc....."sv,
    ".....hhcbbggggbbbbbbbcebbb.."sv,
    ".....hhhhhccccccccceeeegggf."sv,
    ".....hhcchhhhhdddddeeee..bib"sv,
    ".....hhcchhhhhdddddeeee..bib"sv,
    ".....hhcchhhhhdddddeeee..bib"sv,
    ".....hhcchhhhhdddddeeee..bib"sv,
    ".....ehcchhhhhdddddeeeebbii."sv,
    ".....ehhchhhhhdddddeeeeggib."sv,
    ".....behchhhhhddddeeeebbb..."sv,
    ".....bedddddddddddeeeeb....."sv,
    "......beddddddddddeeeb......"sv,
    ".......eeeeeddddeeeee......."sv,
    ".......beeeeeeeeeeeeb......."sv,
    "..........bbbbbbbb.........."sv,
};
constexpr int kSteamRows = 10;
constexpr std::array kMouthCols = {10, 13, 16};
constexpr std::array<double, 3> kStrandPhase = {0.0, 2.0943951, 4.1887902};

    // Three overlapping puffs per strand, evenly spaced through the taller column, so a new one is always spawning at the rim as an older one dissipates near the top continuous rising smoke, no gaps.
constexpr std::array kPuffOffsets = {0, 3, 6};
constexpr int kCycleFrames = kSteamRows;  // one row of rise per frame -> loops seamlessly

int CurrentFrameIndex()
{
    const auto elapsed = std::chrono::steady_clock::now().time_since_epoch();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
    return static_cast<int>((ms / CoffeeMug::kFrameIntervalMs) % kCycleFrames);
}

std::array<std::string, kSteamRows> GenerateSteamRows(int frame)
{
    std::array<std::string, kSteamRows> rows;
    for (auto& r : rows) r = std::string(kWidth, '.');

    for (int s = 0; s < 3; ++s) {
        for (const int puffOffset : kPuffOffsets) {
            const int age = (frame + puffOffset) % kCycleFrames;
            const int row = (kSteamRows - 1) - age;
            if (row < 0 || row >= kSteamRows) continue;

            const double t = static_cast<double>(age) / kCycleFrames;
            const double drift = 1.6 * std::sin(t * 3.1415 * 1.4 + kStrandPhase[s]) +
                                  0.5 * std::sin(t * 7.0 + kStrandPhase[s] * 1.7);
            int col = kMouthCols[s] + static_cast<int>(std::lround(drift));
            col = std::clamp(col, 0, kWidth - 1);

            // Eases in faint as it leaves the rim, peaks mid-rise, then
            // eases back out as it disperses  avoids a bright pixel
            // "popping" into existence, which read as spitting rather than a slow, smooth wisp of air.
            const char shade = (age <= 1 || age >= kCycleFrames - 2) ? 'k' : (age <= 3 || age >= kCycleFrames - 4) ? 'j': 'a';
            rows[row][static_cast<std::size_t>(col)] = shade;
        }
    }
    return rows;
}

const std::unordered_map<char, Color>& Palette()
{
    static const std::unordered_map<char, Color> palette = {
        {'a', Color::RGB(215, 216, 217)},
        {'j', Color::RGB(178, 181, 184)},
        {'k', Color::RGB(130, 134, 138)},
        {'b', Color::RGB(58, 33, 22)},
        {'c', Color::RGB(249, 236, 206)},
        {'d', Color::RGB(233, 206, 157)},
        {'e', Color::RGB(204, 169, 116)},
        {'f', Color::RGB(154, 101, 61)},
        {'g', Color::RGB(93, 49, 27)},
        {'h', Color::RGB(237, 215, 170)},
        {'i', Color::RGB(72, 38, 21)},
    };
    return palette;
}

Element RenderRow(std::string_view row, const std::unordered_map<char, Color>& palette)
{
    Elements cells;
    cells.reserve(row.size());
    for (const char ch : row) {
        if (ch == '.') {
            cells.push_back(text("  "));
            continue;
        }
        cells.push_back(text("  ") | bgcolor(palette.at(ch)));
    }
    return hbox(std::move(cells));
}

}

ftxui::Component CoffeeMug::component()
{
    return Renderer([] { return CoffeeMug::render(); });
}

ftxui::Element CoffeeMug::render()
{
    const auto& palette = Palette();
    const auto steam = GenerateSteamRows(CurrentFrameIndex());

    Elements rows;
    rows.reserve(kSteamRows + kBody.size());
    for (const auto& row : steam) rows.push_back(RenderRow(row, palette));
    for (const auto& row : kBody) rows.push_back(RenderRow(row, palette));
    return vbox(std::move(rows));
}
