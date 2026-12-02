#include "Game.h"
#include <algorithm>

// ================= ham cua thay =================

void Game::initBoard() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            board[i][j] = (i == H - 1 || j == 0 || j == W - 1) ? CELL_WALL : CELL_EMPTY;
}

bool Game::canMove(int dx, int dy) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur.shape[i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt < 0 || yt >= H - 1) return false;
                if (board[yt][xt] != CELL_EMPTY) return false;
            }
    return true;
}

void Game::block2Board() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur.shape[i][j] != ' ') board[y + i][x + j] = cur.shape[i][j];
}

void Game::boardDelBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur.shape[i][j] != ' ') board[y + i][x + j] = CELL_EMPTY;
}

int Game::removeLine() {
    clearedRows.clear();
    int removed = 0;
    for (int r = H - 2; r >= 0; r--) {
        bool full = true;
        for (int c = 1; c < W - 1; c++)
            if (board[r][c] == CELL_EMPTY) { full = false; break; }
        if (!full) continue;
        clearedRows.push_back(r - removed);   // vi tri hang truoc khi dich
        removed++;
        for (int k = r; k > 0; k--)
            for (int c = 1; c < W - 1; c++) board[k][c] = board[k - 1][c];
        for (int c = 1; c < W - 1; c++) board[0][c] = CELL_EMPTY;
        r++;                                  // kiem tra lai hang vua dich xuong
    }
    return removed;
}

// ================= ham them =================

void Game::reset(Mode m) {
    mode = m;
    score = 0; level = 1; lines = 0;
    elapsed = 0.f; over = false; won = false;
    holdType = PIECE_NONE; holdUsed = false;
    events.clear(); clearedRows.clear();
    bag = Bag();
    for (int i = 0; i < 3; i++) next[i] = bag.next();
    initBoard();
    spawn();
}

void Game::spawn() {
    cur.reset(next[0]);
    next[0] = next[1]; next[1] = next[2]; next[2] = bag.next();
    x = W / 2 - 2; y = 0;
    holdUsed = false;
    if (!canMove(0, 0)) {                 
        over = true;
        events.push_back(GameEvent::GameOver);
        return;
    }
    block2Board();
}
void Game::moveLeft() {
    boardDelBlock();
    bool ok = canMove(-1, 0);
    if (ok) x--;
    block2Board();
    if (ok) events.push_back(GameEvent::Move);
}

void Game::moveRight() {
    boardDelBlock();
    bool ok = canMove(1, 0);
    if (ok) x++;
    block2Board();
    if (ok) events.push_back(GameEvent::Move);
}

bool Game::softDrop() {
    boardDelBlock();
    bool ok = canMove(0, 1);
    if (ok) y++;
    block2Board();
    return ok;
}

void Game::hardDrop() {
    boardDelBlock();
    int dropped = 0;
    while (canMove(0, 1)) { y++; dropped++; }
    block2Board();
    score += 2 * dropped;
    events.push_back(GameEvent::HardDrop);
    lockPiece();
}

void Game::rotate() {
    boardDelBlock();
    cur.rotateCW();
    static const int kicks[] = { 0, -1, 1, -2, 2 };
    bool ok = false;
    for (int dx : kicks)
        if (canMove(dx, 0)) { x += dx; ok = true; break; }
    if (!ok) cur.rotateCCW();
    block2Board();
    if (ok) events.push_back(GameEvent::Rotate);
}

void Game::hold() {
    if (holdUsed) return;
    boardDelBlock();
    int t = cur.type;
    if (holdType == PIECE_NONE) {
        holdType = t;
        spawn();                           // spawn tu dat lai holdUsed = false
    } else {
        cur.reset(holdType);
        holdType = t;
        x = W / 2 - 2; y = 0;
        if (!canMove(0, 0)) { over = true; events.push_back(GameEvent::GameOver); return; }
        block2Board();
    }
    holdUsed = true;
    events.push_back(GameEvent::Hold);
}


void Game::tick() {
    if (over || won) return;
    if (!softDrop()) lockPiece();
}

void Game::update(float dt) {
    if (over || won) return;
    elapsed += dt;
    if (mode == Mode::Ultra && elapsed >= 120.f) {
        won = true;
        events.push_back(GameEvent::Win);
    }
}

int Game::fallInterval() const {
    return std::max(80, 800 - (level - 1) * 70);
}

int Game::ghostY() {
    boardDelBlock();

    int oldY = y;

    while (canMove(0, 1))
        y++;

    int gy = y;

    y = oldY;

    block2Board();

    return gy;
}

void Game::lockPiece() {
    events.push_back(GameEvent::Lock);
    int n = removeLine();
    if (n > 0) {
        static const int POINTS[5] = { 0, 100, 300, 500, 800 };
        score += POINTS[n] * level;
        lines += n;
        events.push_back(n == 4 ? GameEvent::Tetris : GameEvent::LineClear);
        int newLevel = lines / 10 + 1;
        if (newLevel > level) {
            level = newLevel;
            events.push_back(GameEvent::LevelUp);
        }
        if (mode == Mode::Sprint && lines >= 40) {
            won = true;
            events.push_back(GameEvent::Win);
            return;
        }
    }
    spawn();
}
