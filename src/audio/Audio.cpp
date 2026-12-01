#include "Audio.h"
#include "../Paths.h"

bool Audio::load() {
    static const char* FILES[SFX_COUNT] = {
        "move.wav", "rotate.wav", "harddrop.wav", "lock.wav", "line.wav", "tetris.wav",
        "levelup.wav", "hold.wav", "gameover.wav", "win.wav", "menu.wav" };
    bool all = true;
    for (int i = 0; i < SFX_COUNT; i++) {
        loaded[i] = buf[i].loadFromFile(assetPath(std::string("sounds/") + FILES[i]));
        all = all && loaded[i];
    }
    hasMusic = music.openFromFile(assetPath("sounds/music.ogg"));
    if (hasMusic) { music.setLoop(true); music.setVolume(40.f); }
    return all && hasMusic;
}

void Audio::play(Sfx s) {
    if (!loaded[s]) return;
    while (!playing.empty() && playing.front().getStatus() == sf::Sound::Stopped)
        playing.pop_front();                        // don am thanh da phat xong
    if (playing.size() > 32) playing.pop_front();   // SFML gioi han so am thanh cung luc
    playing.emplace_back(buf[s]);
    playing.back().setVolume(sfxVolume);
    playing.back().play();
}

void Audio::onEvent(GameEvent e) {
    switch (e) {
    case GameEvent::Move:      play(MOVE); break;
    case GameEvent::Rotate:    play(ROTATE); break;
    case GameEvent::HardDrop:  play(HARD_DROP); break;
    case GameEvent::Lock:      play(LOCK); break;
    case GameEvent::LineClear: play(LINE); break;
    case GameEvent::Tetris:    play(TETRIS); break;
    case GameEvent::LevelUp:   play(LEVEL_UP); break;
    case GameEvent::Hold:      play(HOLD); break;
    case GameEvent::GameOver:  play(GAME_OVER); stopMusic(); break;
    case GameEvent::Win:       play(WIN); stopMusic(); break;
    }
}

void Audio::playMenu()  { play(MENU); }
void Audio::playMusic() { if (hasMusic && music.getStatus() != sf::Music::Playing) music.play(); }
void Audio::pauseMusic(){ if (hasMusic) music.pause(); }
void Audio::stopMusic() { if (hasMusic) music.stop(); }
void Audio::setMusicVolume(float v) { music.setVolume(v); }
void Audio::setSfxVolume(float v)   { sfxVolume = v; }
