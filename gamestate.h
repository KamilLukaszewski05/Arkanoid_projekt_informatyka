#include "paletka.h"
#include "pilka.h"
#include "stone.h"
#include <fstream>

struct BlockData {
    float x, y;
    int hp;
};

class Gamestate {
    private:
        sf::Vector2f paddlePosition; 
        sf::Vector2f ballPosition;
        sf::Vector2f ballVelocity; 
        std::vector<BlockData> blocks; 
    public:
        Gamestate(Paletka& pal, Pilka& p);
        void capture(Paletka& pal, Pilka& p){
            paddlePosition = {pal.getX(),pal.getY()};
            ballPosition = {p.getX(),p.getY()};
            ballVelocity = {p.getVx(),p.getVy()};
        };
        bool saveToFile(const std::string& filename){
            std::ofstream file(filename);
            if (!file.is_open()) return false;
            file << paddlePosition.x << " " << paddlePosition.y << "\n";
            file << ballPosition.x << " " << ballPosition.y << " " 
                 << ballVelocity.x << " " << ballVelocity.y << "\n";
            file.close();
            return true;
        }
};