#include "HighScore.h"
#include <algorithm>
#include <fstream>
#include <sstream>

// Sap xep top 10 theo tung mode
static bool better(const ScoreEntry& a, const ScoreEntry& b) {
    if (a.mode == Mode::Sprint) return a.seconds < b.seconds;   // Sprint: nhanh hon la hon
    return a.score > b.score;
}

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

std::vector<ScoreEntry> HighScore::top(Mode m) const {
    std::vector<ScoreEntry> v;
    for (const auto& e : entries) if (e.mode == m) v.push_back(e);
    std::sort(v.begin(), v.end(), better);
    if (v.size() > 10) v.resize(10);
    return v;
}

bool HighScore::add(const ScoreEntry& e) {
    entries.push_back(e);
    auto t = top(e.mode);
    // giu lai top 10 cua mode nay + toan bo mode khac
    std::vector<ScoreEntry> keep;
    for (const auto& x : entries) if (x.mode != e.mode) keep.push_back(x);
    bool in = false;
    for (const auto& x : t) {
        keep.push_back(x);
        if (x.score == e.score && x.seconds == e.seconds && x.date == e.date) in = true;
    }
    entries = keep;
    save();
    return in;
}