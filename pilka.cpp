#include "pilka.h"
#include <cmath>


Pilka::Pilka(int sx, int sy, int svx, int svy, int sradius){ //konstruktor
    x = sx; 
    y = sy;
    vx = svx;
    vy = svy;
    radius = sradius;
    shape.setRadius(radius); 
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

//metoda realizująca ruch
void Pilka::move(){ 
    x+=vx;
    y+=vy;
    shape.setPosition({x, y});
}

//odbicia i kolizje
void Pilka::bounceX(){vx = -vx;}

void Pilka::bounceY(){vy = -vy;}

void Pilka::collideWalls(float width, float height){
    if(x - radius <= 0){
        bounceX();
        x=0+radius;
    } 
    if(x + radius >=width){
        bounceX();
        x=width-radius;
    }
    if(y-radius<=0){
        bounceY();
        y=0+radius;
    }
}

bool Pilka::collidePaddle(const Paletka& p){
    if(x >= (p.getX() - p.getSzerokosc()/2) && x <= (p.getX() + p.getSzerokosc()/2) && (y + radius) >= (p.getY() - p.getWysokosc()/2) && (y - radius) < (p.getY() - p.getWysokosc()/2)){
        vy = -std::abs(vy);
        y = (p.getY() - p.getWysokosc()/2) - radius;
        shape.setPosition({x, y});
        return true;
    }
    else{
        return false;
    }
    
}

bool Pilka::collideStone(Stone& s){
    if (s.isDestroyed() == true){
        return false;
    }
    // Krawędzie:
    float lewa = s.getPosition().x;
    float prawa = s.getPosition().x + s.getSize().x;
    float gorna = s.getPosition().y;
    float dolna = s.getPosition().y + s.getSize().y;
    if(((x+radius)>lewa && (x-radius)<prawa && (y+radius)>gorna && (y-radius)<dolna)){
        //obliczanie odległości od krawędzi, tylko odległość od krawędzi odnijającej będzie 0
        float odl_lewa = (x + radius) - lewa;
        float odl_prawa = (x-radius) - prawa;
        float odl_gorna = (y+radius) - gorna;
        float odl_dolna = (y-radius) - dolna;
        float minX = std::min(std::abs(odl_lewa), std::abs(odl_prawa));
        float minY = std::min(std::abs(odl_gorna), std::abs(odl_dolna)); //zastosowane wartości bezwzględne ze względu na różne znaki
        if(minX < minY){
            bounceX();
            if (std::abs(odl_lewa)<std::abs(odl_prawa)){
                x = lewa - radius;
                shape.setPosition({x, y});
            }
            else{
                x = prawa + radius;
                shape.setPosition({x, y});
            }
        }
        else{
            bounceY();
            if(std::abs(odl_gorna)<std::abs(odl_dolna)){
                y = gorna - radius;
                shape.setPosition({x, y});
            }
            else{
                y = dolna + radius;
                shape.setPosition({x, y});
            }
        }
        s.trafienie();
        return true;
    }
    return false;
}

void Pilka::draw(sf::RenderTarget& target){ //wyświetlanie
    target.draw(shape);
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel){ // wgrywanie pozycji i prędkości piłki
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x,y});
}