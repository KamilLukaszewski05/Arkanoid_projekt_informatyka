#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
class Paletka {
    private:
        float x;
        float y;
        float szerokosc;
        float wysokosc;
        float predkosc;
        sf::RectangleShape shape;
    public:
        Paletka(int sx, int sy, int svx, int sszer, int swys);
        void moveLeft();
        void moveRight();
        void clampToBounds(float width);
        void draw(sf::RenderTarget& target);
        void setPosition(sf::Vector2f pos);
        float getX() const {return x;};
        float getY() const {return y;};
        float getSzerokosc() const {return szerokosc;};
        float getWysokosc() const {return wysokosc;};
};