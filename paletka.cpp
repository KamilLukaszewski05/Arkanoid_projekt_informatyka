#include "paletka.h"

Paletka::Paletka(int sx, int sy, int svx, int sszer, int swys){
    x = sx;
    y = sy;
    predkosc = svx;
    szerokosc = sszer;
    wysokosc = swys;
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc/2, wysokosc/2});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color(0,255,0));
}

void Paletka::moveLeft(){
    x = x - predkosc;
    shape.setPosition({x,y});
}

void Paletka::moveRight(){
    x = x + predkosc;
    shape.setPosition({x,y});
}

void Paletka::clampToBounds(float width){
    if ((x-szerokosc/2 <= 0)){
        x = szerokosc/2;
        shape.setPosition({x,y});
        std::cout << "LEWA GRANICA";
    }
    if ((x+szerokosc/2 >= width)){
        x = width - szerokosc/2;
        shape.setPosition({x,y});
        std::cout << "PRAWA GRANICA";
    }
}

void Paletka::draw(sf::RenderTarget& target){
    target.draw(shape);
}

void Paletka::setPosition(sf::Vector2f pos){
    x = pos.x;
    y = pos.y;
    shape.setPosition({x,y});
}

