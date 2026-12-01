#include "Renderer.h"
#include "Layout.h"
#include "../Paths.h"
#include <cstdio>

bool Renderer::init() {
    return font.loadFromFile(assetPath("fonts/BeVietnamPro-SemiBold.ttf"));
}

void Renderer::drawText(sf::RenderWindow& win, const std::string& s, float x, float y,
                        unsigned size, sf::Color c, bool center) {
    sf::Text t(sf::String::fromUtf8(s.begin(), s.end()), font, size);   // fromUtf8 de hien tieng Viet
    t.setFillColor(c);
    if (center) {
        sf::FloatRect b = t.getLocalBounds();
        t.setOrigin(b.left + b.width / 2.f, 0.f);
    }
    t.setPosition(x, y);
    win.draw(t);
}

void Renderer::drawCell(sf::RenderWindow& win, float px, float py, sf::Color c, bool ghost) {
    sf::RectangleShape r({ CELL - 2.f, CELL - 2.f });
    r.setPosition(px + 1.f, py + 1.f);
    if (ghost) {
        r.setFillColor(sf::Color::Transparent);
        r.setOutlineThickness(-2.f);
        r.setOutlineColor(sf::Color(c.r, c.g, c.b, 140));
    } else {
        r.setFillColor(c);
    }
    win.draw(r);
}

void Renderer::drawMini(sf::RenderWindow& win, int type, float x, float y, const Theme& th) {
    if (type == PIECE_NONE) return;
    Piece p; p.reset(type);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (p.shape[i][j] != ' ') {
                sf::RectangleShape r({ 22.f, 22.f });
                r.setPosition(x + j * 24.f, y + i * 24.f);
                r.setFillColor(th.piece[type]);
                win.draw(r);
            }
}

void Renderer::drawGame(sf::RenderWindow& win, Game& g, const Theme& th, sf::Vector2f off) {
    // nen board
    sf::RectangleShape bg({ float(W * CELL), float(H * CELL) });
    bg.setPosition(BOARD_X + off.x, BOARD_Y + off.y);
    bg.setFillColor(th.boardBg);
    win.draw(bg);

    // ghost: ve truoc de khoi that de len
    int gy = g.ghostY();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (g.cur.shape[i][j] != ' ' && gy != g.y)
                drawCell(win, cellX(g.x + j) + off.x, cellY(gy + i) + off.y, th.piece[g.cur.type], true);

    // board (gom ca khoi dang roi, theo quy uoc cua thay)
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++) {
            char ch = g.board[r][c];
            if (ch == CELL_EMPTY) continue;
            sf::Color col = (ch == CELL_WALL) ? th.wall : th.piece[pieceTypeOf(ch)];
            drawCell(win, cellX(c) + off.x, cellY(r) + off.y, col);
        }

    // khung trai: hold
    drawText(win, "HOLD", 24, 20, 20, th.text);
    drawMini(win, g.holdType, 30, 60, th);

    // khung phai: next + chi so
    float rx = float(BOARD_X + W * CELL + 20);
    drawText(win, "NEXT", rx, 20, 20, th.text);
    for (int k = 0; k < 3; k++) drawMini(win, g.next[k], rx + 6, 60.f + k * 80.f, th);

    char buf[64];
    std::snprintf(buf, sizeof buf, "%d", g.score);
    drawText(win, "SCORE", rx, 330, 16, th.accent);  drawText(win, buf, rx, 352, 24, th.text);
    std::snprintf(buf, sizeof buf, "%d", g.level);
    drawText(win, "LEVEL", rx, 400, 16, th.accent);  drawText(win, buf, rx, 422, 24, th.text);
    std::snprintf(buf, sizeof buf, "%d", g.lines);
    drawText(win, "LINES", rx, 470, 16, th.accent);  drawText(win, buf, rx, 492, 24, th.text);
    if (g.mode != Mode::Marathon) {
        float t = (g.mode == Mode::Ultra) ? 120.f - g.elapsed : g.elapsed;
        if (t < 0) t = 0;
        std::snprintf(buf, sizeof buf, "%d:%04.1f", int(t) / 60, t - 60 * (int(t) / 60));
        drawText(win, "TIME", rx, 540, 16, th.accent);  drawText(win, buf, rx, 562, 24, th.text);
    }
}

void Renderer::drawMenu(sf::RenderWindow& win, const std::string& title,
                        const std::vector<std::string>& items, int selected, const Theme& th) {
    sf::RectangleShape shade({ float(WIN_W), float(WIN_H) });
    shade.setFillColor(sf::Color(0, 0, 0, 170));
    win.draw(shade);
    drawText(win, title, WIN_W / 2.f, 120, 44, th.accent, true);
    for (size_t i = 0; i < items.size(); i++) {
        bool on = int(i) == selected;
        drawText(win, (on ? "> " : "") + items[i], WIN_W / 2.f, 240.f + i * 50.f, on ? 28 : 24,
                 on ? th.text : sf::Color(th.text.r, th.text.g, th.text.b, 150), true);
    }
}

static std::string shorten(const std::string& utf8, std::size_t maxChars) {
    sf::String s = sf::String::fromUtf8(utf8.begin(), utf8.end());
    if (s.getSize() <= maxChars) return utf8;
    s = s.substring(0, maxChars - 1) + sf::String(L"\u2026");
    auto u = s.toUtf8();
    return std::string(u.begin(), u.end());
}

void Renderer::drawResult(sf::RenderWindow& win, const Game& g, const HighScore& hs,
                          const std::vector<OnlineEntry>& online, const std::string& onlineStatus,
                          const Theme& th) {
    sf::RectangleShape shade({ float(WIN_W), float(WIN_H) });
    shade.setFillColor(sf::Color(0, 0, 0, 200));
    win.draw(shade);
    drawText(win, g.won ? "HOÀN THÀNH!" : "GAME OVER", WIN_W / 2.f, 50, 40, th.accent, true);
    char buf[96];
    std::snprintf(buf, sizeof buf, "Điểm %d  ·  %d hàng  ·  %.1f giây", g.score, g.lines, g.elapsed);
    drawText(win, buf, WIN_W / 2.f, 108, 20, th.text, true);

    const bool sprint = g.mode == Mode::Sprint;
    const float rowY = 195.f, rowH = 27.f;
    const sf::Color dim(th.text.r, th.text.g, th.text.b, 150);

    // cot trai: top 10 tren may
    const float lx = 40.f;
    drawText(win, "TRÊN MÁY", lx, 155, 20, th.accent);
    auto top = hs.top(g.mode);
    for (size_t i = 0; i < top.size(); i++) {
        const ScoreEntry& e = top[i];
        float y = rowY + i * rowH;
        std::snprintf(buf, sizeof buf, "%zu.", i + 1);
        drawText(win, buf, lx, y, 17, dim);
        if (sprint) std::snprintf(buf, sizeof buf, "%.1f s", e.seconds);
        else        std::snprintf(buf, sizeof buf, "%d", e.score);
        drawText(win, buf, lx + 36, y, 17, th.text);
        drawText(win, e.date, lx + 150, y, 17, dim);
    }

    // cot phai: top 10 online (ten dai thi cat bot cho khoi de len cot diem)
    const float rx = 380.f;
    drawText(win, "ONLINE", rx, 155, 20, th.accent);
    for (size_t i = 0; i < online.size() && i < 10; i++) {
        const OnlineEntry& e = online[i];
        float y = rowY + i * rowH;
        std::snprintf(buf, sizeof buf, "%zu.", i + 1);
        drawText(win, buf, rx, y, 17, dim);
        drawText(win, shorten(e.name, 12), rx + 36, y, 17, th.text);
        if (sprint) std::snprintf(buf, sizeof buf, "%.1f s", e.seconds);
        else        std::snprintf(buf, sizeof buf, "%d", e.score);
        drawText(win, buf, rx + 230, y, 17, th.text);
    }
    if (!onlineStatus.empty())
        drawText(win, onlineStatus, rx, online.empty() ? rowY : rowY + 10 * rowH + 4, 17, th.accent);

    drawText(win, "Enter: chơi lại    Esc: về menu", WIN_W / 2.f, 580, 18, th.text, true);
}

void Renderer::drawNameInput(sf::RenderWindow& win, const std::string& name, const Theme& th) {
    sf::RectangleShape shade({ float(WIN_W), float(WIN_H) });
    shade.setFillColor(sf::Color(0, 0, 0, 200));
    win.draw(shade);
    drawText(win, "TÊN NGƯỜI CHƠI", WIN_W / 2.f, 150, 36, th.accent, true);
    drawText(win, "Tên này hiện trên bảng xếp hạng online", WIN_W / 2.f, 210, 18, th.text, true);

    sf::RectangleShape box({ 360.f, 52.f });
    box.setPosition(WIN_W / 2.f - 180.f, 270.f);
    box.setFillColor(th.boardBg);
    box.setOutlineThickness(2.f);
    box.setOutlineColor(th.accent);
    win.draw(box);
    drawText(win, name + "_", WIN_W / 2.f, 280, 26, th.text, true);

    drawText(win, "Tối đa 16 ký tự", WIN_W / 2.f, 340, 16,
             sf::Color(th.text.r, th.text.g, th.text.b, 150), true);
    drawText(win, "Enter: xong    Esc: bỏ qua", WIN_W / 2.f, 420, 18, th.text, true);
}
