#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"
#include <fstream>
#include <string>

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
        Gamestate() = default;
        void capture(const Paletka& pal, const Pilka& p, const std::vector<Stone>& stones);
        sf::Vector2f getPaddlePosition() const {return paddlePosition;}; 
        sf::Vector2f getBallPosition() const {return ballPosition;};
        sf::Vector2f getBallVelocity() const {return ballVelocity;};
        std::vector<BlockData> getBlocks() const {return blocks;};
        bool saveToFile(const std::string& filename) const;
        bool loadFromFile(const std::string& filename);
        void apply(Paletka& pal, Pilka& p, std::vector<Stone>& stones, sf::Vector2f blockSize) const;
};