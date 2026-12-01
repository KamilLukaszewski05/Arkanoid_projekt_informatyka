#include "paletka.h"

Paletka::Paletka(int sx, int sy, int svx, int sszer, int swys){
    if(sszer >= -640 && sszer <= 640){szerokosc = sszer;}
    else{szerokosc = 10;}
    if(sx>=(0 + szerokosc/2) && sx<=(640 - szerokosc/2)){x = sx;}
    else{x = 100;}
    if(sy>=0 && sy<=480){y = sy;}
    else{y = 100;}
    if(svx >= -640 && svx <= 640){predkosc = svx;}
    else{predkosc = 10;}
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

