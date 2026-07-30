#ifndef CAFFEINETUI_PALETTE_H
#define CAFFEINETUI_PALETTE_H

#include <ftxui/screen/color.hpp>
#include <vector>

namespace Palette {

inline const std::vector<ftxui::Color>& gradientPalette() {
    static const std::vector<ftxui::Color> v = {
      ftxui::Color::RGB(245, 240, 235),
      ftxui::Color::RGB(235, 220, 200),
      ftxui::Color::RGB(220, 195, 165),
      ftxui::Color::RGB(200, 170, 135),
      ftxui::Color::RGB(180, 145, 105),
      ftxui::Color::RGB(165, 125,  85),
      ftxui::Color::RGB(145, 105,  65),
      ftxui::Color::RGB(125,  85,  50),
      ftxui::Color::RGB(100,  65,  35),
      ftxui::Color::RGB( 80,  50,  25),
      ftxui::Color::RGB( 60,  35,  15),
      ftxui::Color::RGB( 40,  25,  10),
    };
    return v;
  }
}
#endif