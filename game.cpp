#include "game.h"
#include "gamestate.h"
#include <iostream>

// void Game::processEvents() {
//     while (const std::optional event = m_window.pollEvent()) {
//         
//         }
//     }
// }

Game::Game()
    :m_paletka(320.f, 440.f, 8.f, 100.f, 20.f),
    m_pilka(320.f, 200.f, 4.f, 3.f, 8.f)
    {
        if (!font.openFromFile("arial.ttf")){
            std::cerr << "Blad ladowania czcionki arial.ttf\n";
        }
        reset();
    }
    
    

void Game::reset(){
    {
        m_isGameOver = false;
        m_score = 0;
        m_paletka = Paletka(320.f, 440.f, 8.f, 100.f, 20.f);
        m_pilka = Pilka(320.f, 200.f, 4.f, 3.f, 8.f);
        m_bloki.clear();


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
}

void Game::update(sf::Time dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }

    m_paletka.clampToBounds(WIDTH);
    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }
    for (auto& blok : m_bloki) {
        if (m_pilka.collideStone(blok)) {
            m_score += 1;
            break;
        }
    }
    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_isGameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    // m_window.clear(sf::Color(20, 20, 30));
    if (m_isGameOver){
        komunikatPrzegrana(target);
        return;
    }
    if (isWin()){
        komunikatWygrana(target);
        return;
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
    // m_window.display();
}

Gamestate Game::createSnapshot() const{
    Gamestate stan;
    stan.capture(m_paletka, m_pilka, m_bloki);
    return stan;
}

void Game::applyState(const Gamestate& state){
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
    state.apply(m_paletka,m_pilka,m_bloki,{ROZMIAR_BLOKU_X,ROZMIAR_BLOKU_Y});
    m_isGameOver = false;
}

void Game::komunikatWygrana(sf::RenderTarget& target){
    
    sf::Text t(font);
    t.setFont(font);	
	t.setFillColor(sf::Color::Green);
	t.setString("Wygrales");
	t.setPosition(sf::Vector2f({WIDTH/2, HEIGHT/2}));
    target.draw(t);
}

void Game::komunikatPrzegrana(sf::RenderTarget& target){
    m_bloki.clear();
    m_paletka.setPosition({-1000,-1000});
    m_pilka.reset({-1000,-1000},{0,0});
    sf::Text t(font);
    t.setFont(font);	
	t.setFillColor(sf::Color::Red);
	t.setString("Przegrales");
	t.setPosition(sf::Vector2f({WIDTH/2, HEIGHT/2}));
    target.draw(t);
}

bool Game::isWin() const {
    for (size_t i = 0; i < m_bloki.size(); i++){
        if (!m_bloki[i].isDestroyed()){
            return false;
        }
    }
    return true;
}

// void Game::run() {
//     while (m_window.isOpen()) {
//         processEvents();
//         update();
//         render();
//         std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
//                   << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
//     }
// }