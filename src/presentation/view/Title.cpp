#include "Title.h"
#include "../Palette.h"

#include <vector>
#include <string_view>

using namespace ftxui;

ftxui::Component Title::component()
{
    return Renderer([] { return Title::render_title(); });
}

Element Title::render_title()
{
    using namespace std::string_view_literals;

    static constexpr auto raw_lines = {
        "                                                            "sv,
        "              ▄▄   ▄▄                      ▄▄▄▄▄▄▄▄▄        "sv,
        "             ██   ██        ▀▀             ▀▀▀███▀▀▀    ▀▀  "sv,
        "▄████  ▀▀█▄ ▀██▀ ▀██▀ ▄█▀█▄ ██  ████▄ ▄█▀█▄   ███ ██ ██ ██  "sv,
        "██    ▄█▀██  ██   ██  ██▄█▀ ██  ██ ██ ██▄█▀   ███ ██ ██ ██  "sv,
        "▀████ ▀█▄██  ██   ██  ▀█▄▄▄ ██▄ ██ ██ ▀█▄▄▄   ███ ▀██▀█ ██▄ "sv,
        "                                                            "sv,
        "                                                            "sv
    };

    const auto& palette = Palette::gradientPalette();
    Elements line_elements;
    line_elements.reserve(raw_lines.size());

    size_t line_idx = 0;
    for (const auto line : raw_lines) {
        size_t color_idx = (line_idx * palette.size()) / raw_lines.size();
        line_elements.push_back(text(std::string(line)) | color(palette[color_idx]));
        ++line_idx;
    }

    return vbox(std::move(line_elements));
}
