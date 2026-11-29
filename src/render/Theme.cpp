
#include "Theme.h"
#include "../Paths.h"
#include <fstream>

const Theme THEMES[] = {
    { "Classic",
      sf::Color(20, 24, 38), sf::Color(10, 12, 20), sf::Color(35, 40, 58), sf::Color(90, 96, 120),
      sf::Color(235, 238, 245), sf::Color(80, 200, 220),
      { sf::Color(0, 240, 240), sf::Color(240, 240, 0), sf::Color(160, 0, 240), sf::Color(0, 240, 0),
        sf::Color(240, 0, 0), sf::Color(0, 0, 240), sf::Color(240, 160, 0) } },

    { "Dark",
      sf::Color(14, 14, 16), sf::Color(24, 24, 28), sf::Color(38, 38, 44), sf::Color(70, 70, 80),
      sf::Color(210, 210, 215), sf::Color(200, 200, 210),
      { sf::Color(120, 190, 200), sf::Color(210, 200, 120), sf::Color(170, 140, 200), sf::Color(140, 190, 130),
        sf::Color(200, 120, 120), sf::Color(120, 140, 200), sf::Color(210, 160, 110) } },

    { "Neon",
      sf::Color(8, 0, 20), sf::Color(16, 4, 34), sf::Color(50, 20, 80), sf::Color(255, 0, 170),
      sf::Color(255, 255, 255), sf::Color(0, 255, 200),
      { sf::Color(0, 255, 255), sf::Color(255, 255, 0), sf::Color(255, 0, 255), sf::Color(57, 255, 20),
        sf::Color(255, 40, 80), sf::Color(60, 120, 255), sf::Color(255, 140, 0) } },
};

const int THEME_COUNT = sizeof(THEMES) / sizeof(THEMES[0]);

int loadThemeIndex() {
    std::ifstream in(dataPath("settings.txt"));
    int i = 0;

    if (in >> i && i >= 0 && i < THEME_COUNT)
        return i;

    return 0;
}

void saveThemeIndex(int index) {
    std::ofstream out(dataPath("settings.txt"));
    out << index << '\n';
}
