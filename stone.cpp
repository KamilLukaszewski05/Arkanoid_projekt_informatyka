#include "stone.h"



void Stone::trafienie(){ //wykonywana gdy bloczek jest trafiony przez piłkę
    if (m_jestZniszczony == true){
        return;
    }
    else{
        m_punktyZycia -= 1;
        if(m_punktyZycia <= 0){
            m_jestZniszczony = true;
        }
        aktualizujKolor();
    }
}

void Stone::aktualizujKolor(){ //bloczki zmieniają kolor przy stracie hp
    if (m_punktyZycia >= 0 && m_punktyZycia <= 3){
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

void Stone::draw(sf::RenderTarget &target) const { //wyświetlanie
    if (m_jestZniszczony == false){
        target.draw(*this);
    }
}

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L){ //konstruktor
    m_punktyZycia = L;
    m_jestZniszczony = false;
    this->setPosition(startPos);
    this->setSize(rozmiar);
    setOutlineThickness(2.f);
    aktualizujKolor();
}

const std::array<sf::Color, 4> Stone::m_colorLUT = { //tablica kolorów odpowiadających hp
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};


