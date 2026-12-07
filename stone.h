#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape
{
    private:
        int m_punktyZycia; 
        bool m_jestZniszczony; //Flaga określająca, czy blok został zniszczony)
        static const std::array<sf::Color, 4> m_colorLUT; //Statyczna tablica przeglądowa (LUT) do mapowania HP na kolor).
    public:
        Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);
        void trafienie();
        void aktualizujKolor();
        int getHP() const {return m_punktyZycia;};
        bool isDestroyed() const {return m_jestZniszczony;};
        void draw(sf::RenderTarget &target) const;
};



