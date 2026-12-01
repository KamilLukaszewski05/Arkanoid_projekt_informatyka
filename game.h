#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

class Game {
private:
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

public:
    Game()
        : m_window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test"),
          m_paletka(320.f, 440.f, 8.f, 100.f, 20.f),
          m_pilka(320.f, 200.f, 4.f, 3.f, 8.f)
    {
        m_window.setFramerateLimit(60);

        const int ILOSC_KOLUMN = 6;
        const int ILOSC_WIERSZY = 7;
        const float ROZMIAR_BLOKU_Y = 25.f;
        const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

        for (int w = 0; w < ILOSC_WIERSZY; w++) {
            for (int k = 0; k < ILOSC_KOLUMN; k++) {
                float posX = k * (ROZMIAR_BLOKU_X + 2.f);
                float posY = w * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
                int L = (w < 1) ? 3 : (w < 3) ? 2 : 1;
                m_bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
            }
        }
    }

    void processEvents();
    void update();
    void render();
    void run();
};