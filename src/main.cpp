#include "Paths.h"
#include "core/Game.h"
#include "core/HighScore.h"
#include "input/Input.h"
#include "render/Layout.h"
#include "render/Renderer.h"
#include "render/Theme.h"
#include "render/Particles.h"
#include "audio/Audio.h"
#include <SFML/Graphics.hpp>
#include <ctime>
#include <cstdlib>

enum class Screen { Menu, Playing, Paused, Result };

static std::string today() {
    std::time_t t = std::time(nullptr);
    char buf[16];
    std::strftime(buf, sizeof buf, "%Y-%m-%d", std::localtime(&t));
    return buf;
}

int main(int argc, char** argv) {
    (void)argc;
    initPaths(argv[0]);
    std::srand(unsigned(std::time(nullptr)));

    sf::RenderWindow window(sf::VideoMode(WIN_W, WIN_H), "Tetris - SS004.R11", sf::Style::Close);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);   // tu xu ly giu phim trong Input (DAS/ARR)

    Game game;
    Input input;
    Renderer renderer;
    Particles particles;
    Audio audio;
    HighScore scores;
    renderer.init();
    audio.load();
    scores.load(dataPath("highscores.txt"));
    int themeIdx = loadThemeIndex();
    game.reset(Mode::Marathon);   // de man hinh menu co board phia sau
    game.events.clear();

    Screen screen = Screen::Menu;
    int menuSel = 0, pauseSel = 0;
    float fallTimer = 0.f;
    sf::Clock clock;

    auto startGame = [&](Mode m) {
        game.reset(m);
        input.reset();
        particles.clear();
        fallTimer = 0.f;
        audio.stopMusic();
        audio.playMusic();
        screen = Screen::Playing;
    };

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f;
        const Theme& th = THEMES[themeIdx];

        // ---------- su kien ----------
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) window.close();
            if (screen == Screen::Playing) { input.handleEvent(e); continue; }
            if (e.type != sf::Event::KeyPressed) continue;
            auto k = e.key.code;

            if (screen == Screen::Menu) {
                const int N = 5;   // Marathon, Sprint, Ultra, Theme, Thoat
                if (k == sf::Keyboard::Up)   { menuSel = (menuSel + N - 1) % N; audio.playMenu(); }
                if (k == sf::Keyboard::Down) { menuSel = (menuSel + 1) % N;     audio.playMenu(); }
                if (k == sf::Keyboard::Enter) {
                    if (menuSel == 0) startGame(Mode::Marathon);
                    if (menuSel == 1) startGame(Mode::Sprint);
                    if (menuSel == 2) startGame(Mode::Ultra);
                    if (menuSel == 3) { themeIdx = (themeIdx + 1) % THEME_COUNT; saveThemeIndex(themeIdx); }
                    if (menuSel == 4) window.close();
                }
            } else if (screen == Screen::Paused) {
                const int N = 3;   // Tiep tuc, Choi lai, Ve menu
                if (k == sf::Keyboard::Up)   pauseSel = (pauseSel + N - 1) % N;
                if (k == sf::Keyboard::Down) pauseSel = (pauseSel + 1) % N;
                if (k == sf::Keyboard::Escape) pauseSel = 0;
                if (k == sf::Keyboard::Enter || k == sf::Keyboard::Escape) {
                    if (pauseSel == 0) { input.reset(); audio.playMusic(); screen = Screen::Playing; }
                    if (pauseSel == 1) startGame(game.mode);
                    if (pauseSel == 2) { audio.stopMusic(); screen = Screen::Menu; }
                }
            } else if (screen == Screen::Result) {
                if (k == sf::Keyboard::Enter)  startGame(game.mode);
                if (k == sf::Keyboard::Escape) screen = Screen::Menu;
            }
        }

        // ---------- cap nhat ----------
        if (screen == Screen::Playing) {
            if (window.hasFocus()) input.update(dt);
            for (Action a : input.takeActions()) {
                switch (a) {
                case Action::Left:     game.moveLeft(); break;
                case Action::Right:    game.moveRight(); break;
                case Action::SoftDrop: if (game.softDrop()) { game.score += 1; fallTimer = 0; } break;
                case Action::HardDrop: game.hardDrop(); fallTimer = 0; break;
                case Action::Rotate:   game.rotate(); break;
                case Action::Hold:     game.hold(); break;
                case Action::Pause:    pauseSel = 0; audio.pauseMusic(); screen = Screen::Paused; break;
                }
                if (game.over || game.won || screen != Screen::Playing) break;
            }

            if (screen == Screen::Playing && !game.over && !game.won) {
                game.update(dt);
                fallTimer += dt * 1000.f;
                if (fallTimer >= game.fallInterval()) { fallTimer = 0; game.tick(); }
            }

            // phat tieng va hieu ung theo su kien
            for (GameEvent ev : game.events) {
                audio.onEvent(ev);
                if (ev == GameEvent::LineClear || ev == GameEvent::Tetris)
                    for (int r : game.clearedRows) particles.burstRow(r, th);
                if (ev == GameEvent::Tetris) particles.shake(6.f);
            }
            game.events.clear();

            if (game.over || game.won) {
                if (game.mode != Mode::Sprint || game.won)   // Sprint thua thi khong ghi
                    scores.add({ game.mode, game.score, game.lines, game.elapsed, today() });
                screen = Screen::Result;
            }
        }
        particles.update(dt);

        // ---------- ve ----------
        window.clear(th.bg);
        renderer.drawGame(window, game, th, particles.shakeOffset());
        particles.draw(window);
        if (screen == Screen::Menu)
            renderer.drawMenu(window, "TETRIS",
                { "Marathon", "Sprint 40 hàng", "Ultra 2 phút", std::string("Theme: ") + th.name, "Thoát" },
                menuSel, th);
        if (screen == Screen::Paused)
            renderer.drawMenu(window, "TẠM DỪNG", { "Tiếp tục", "Chơi lại", "Về menu" }, pauseSel, th);
        if (screen == Screen::Result)
            renderer.drawResult(window, game, scores, th);
        window.display();
    }
    return 0;
}
