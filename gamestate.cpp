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

bool Gamestate::saveToFile(const std::string& filename) const{
    std::ofstream file(filename);
    if (!file.is_open()) {return false;};
    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " " 
            << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";
    for (size_t i = 0; i < blocks.size(); i++){
        file << blocks[i].x << " " << blocks[i].y << " " << blocks[i].hp << "\n";
    }
    file.close();
    return true;
}

bool Gamestate::loadFromFile(const std::string& filename){
    std::ifstream file(filename);
    if (!file.is_open()){
        return false;
    }
    std::string label;
    file >> label >> paddlePosition.x >> paddlePosition.y;
    file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y;

    int blocksCount = 0;
    file >> label >> blocksCount;
    blocks.clear();
    for (int i = 0; i < blocksCount; ++i){
        float x,y;
        int hp;
        file >> x >> y >> hp;
        blocks.push_back({x, y, hp});
    }
    file.close();
    return true;
}

void Gamestate::apply(Paletka& pal, Pilka& p, std::vector<Stone>& stones, sf::Vector2f blockSize) const{
    pal.setPosition(paddlePosition);
    p.reset(ballPosition,ballVelocity);
    stones.clear();
    for (size_t i = 0; i < blocks.size(); i++){
        stones.emplace_back(sf::Vector2f{blocks[i].x, blocks[i].y}, blockSize, blocks[i].hp);
    }
}
           

// if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F)) {
//         Gamestate gamestate(m_paletka,m_pilka);
//         gamestate.capture(m_paletka,m_pilka);
//         gamestate.saveToFile("zapis.txt");
//         std::cout << "Gra zapisana\n";
