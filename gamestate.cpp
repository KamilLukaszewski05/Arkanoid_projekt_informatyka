#include "gamestate.h"

void Gamestate::capture(const Paletka& pal, const Pilka& p, const std::vector<Stone>& stones){
    paddlePosition = {pal.getX(),pal.getY()};
    ballPosition = {p.getX(),p.getY()};
    ballVelocity = {p.getVx(),p.getVy()};
    blocks.clear();
    for (size_t i = 0; i < stones.size(); i++){
        if (!stones[i].isDestroyed()){
            BlockData dane;
            dane.x = stones[i].getPosition().x;
            dane.y = stones[i].getPosition().y;
            dane.hp = stones[i].getHP();
            blocks.push_back(dane);
        }
    }
}
           

// if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F)) {
//         Gamestate gamestate(m_paletka,m_pilka);
//         gamestate.capture(m_paletka,m_pilka);
//         gamestate.saveToFile("zapis.txt");
//         std::cout << "Gra zapisana\n";
