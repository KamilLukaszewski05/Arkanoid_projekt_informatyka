#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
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
        Gamestate() = default;
        void capture(const Paletka& pal, const Pilka& p, const std::vector<Stone>& stones){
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
        };
        sf::Vector2f getPaddlePosition() const {return paddlePosition;}; 
        sf::Vector2f getBallPosition() const {return ballPosition;};
        sf::Vector2f getBallVelocity() const {return ballVelocity;};
        std::vector<BlockData> getBlocks() const {return blocks;};
        // bool saveToFile(const std::string& filename){
        //     std::ofstream file(filename);
        //     if (!file.is_open()) return false;
        //     file << paddlePosition.x << " " << paddlePosition.y << "\n";
        //     file << ballPosition.x << " " << ballPosition.y << " " 
        //          << ballVelocity.x << " " << ballVelocity.y << "\n";
        //     file.close();
        //     return true;
        // }
};