#include "Particles.h"
#include "Layout.h"
#include <cstdlib>

static float frand(float a, float b) { return a + (b - a) * (std::rand() / float(RAND_MAX)); }

void Particles::burstRow(int row, const Theme& th) {
    for (int c = 1; c < W - 1; c++)
        for (int k = 0; k < 6; k++) {
            P p;
            p.pos = { cellX(c) + frand(0, CELL), cellY(row) + frand(0, CELL) };
            p.vel = { frand(-160, 160), frand(-260, -40) };
            p.color = th.piece[std::rand() % PIECE_COUNT];
            p.maxLife = p.life = frand(0.4f, 0.8f);
            ps.push_back(p);
        }
}

void Particles::shake(float strength) {
    shakeStrength = strength;
    shakeTime = 0.25f;
}

void Particles::update(float dt) {
    for (auto& p : ps) {
        p.vel.y += 900.f * dt;                 // trong luc
        p.pos += p.vel * dt;
        p.life -= dt;
    }
    for (size_t i = 0; i < ps.size();)
        if (ps[i].life <= 0) { ps[i] = ps.back(); ps.pop_back(); } else i++;

    if (shakeTime > 0) {
        shakeTime -= dt;
        offset = { frand(-shakeStrength, shakeStrength), frand(-shakeStrength, shakeStrength) };
    } else {
        offset = { 0, 0 };
    }
}

void Particles::draw(sf::RenderWindow& win) const {
    sf::RectangleShape r({ 5.f, 5.f });
    for (const auto& p : ps) {
        sf::Color c = p.color;
        c.a = sf::Uint8(255 * (p.life / p.maxLife));
        r.setFillColor(c);
        r.setPosition(p.pos + offset);
        win.draw(r);
    }
}

sf::Vector2f Particles::shakeOffset() const { return offset; }

void Particles::clear() { ps.clear(); shakeTime = 0; offset = { 0, 0 }; }
