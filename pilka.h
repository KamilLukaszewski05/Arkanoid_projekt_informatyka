#pragma once
#include <SFML/Graphics.hpp>
#include "paletka.h"
#include "stone.h"

class Pilka{
    private:
        float x, y;
        float vx, vy;
        float radius;
        sf::CircleShape shape;
    public:
        Pilka(int sx, int sy, int svx, int svy, int sradius);
        void move();
        void bounceX();
        void bounceY();
        void collideWalls(float width, float height);
        bool collidePaddle(const Paletka& p);
        bool collideStone(Stone& s);
        void draw(sf::RenderTarget& target);
        void reset(sf::Vector2f pos, sf::Vector2f vel);
        float getX() const {return x;};
        float getY() const {return y;};
        float getVx() const {return vx;};
        float getVy() const {return vy;};
        float getRadius() const {return radius;};
};