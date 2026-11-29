#include "HighScore.h"
#include <fstream>
#include <sstream>

void HighScore::load(const std::string& p) {
    path = p;
    entries.clear();
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream ss(line);
        int m; ScoreEntry e;
        if (ss >> m >> e.score >> e.lines >> e.seconds >> e.date && m >= 0 && m <= 2) {
            e.mode = static_cast<Mode>(m);
            entries.push_back(e);
        }                                     // dong hong -> bo qua
    }
}

void HighScore::save() const {
    std::ofstream out(path);
    for (const auto& e : entries)
        out << static_cast<int>(e.mode) << ' ' << e.score << ' ' << e.lines << ' '
            << e.seconds << ' ' << e.date << '\n';
}

bool HighScore::add(const ScoreEntry& e) {
    entries.push_back(e);
    save();
    return true;
}

std::vector<ScoreEntry> HighScore::top(Mode m) const {
    std::vector<ScoreEntry> v;
    for (const auto& e : entries) if (e.mode == m) v.push_back(e);
    return v;
}