#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"
#include "gamestate.h"

class Game {
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f; //wymiary okna
    bool m_isGameOver = false;
    int m_score = 0;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    sf::Font font;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    void reset();
    Gamestate createSnapshot() const;
    void applyState(const Gamestate& state);
    bool isWin() const;
    void komunikatWygrana(sf::RenderTarget& target);
    void komunikatPrzegrana(sf::RenderTarget& target);
    bool getisGameOver() const {return m_isGameOver;};
    int getScore() {return m_score;};
    Paletka getPaletka() {return m_paletka;};
    Pilka getPilka() {return m_pilka;};
    std::vector<Stone> getBloki() {return m_bloki;};
};