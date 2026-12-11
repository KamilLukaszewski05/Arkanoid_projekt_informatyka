#include <cassert> 
//polecenie assert z <cassert> nie zwraca nic, jeśli warunek jest spełniony, a jeśli warunek nie został spełniony
//przerywa działanie programu, wypisując dokładną informację o błędzie: jaki warunek, w którym pliku, w której linii
#include <iostream>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

void testPaletka(){ //testy paletki
    Paletka p(320.f, 440.f, 8.f, 100.f, 20.f);
    //test metody moveLeft() - poprawny, gdy paletka przesunie się o 8 w lewo
    p.moveLeft();
    assert(p.getX() == 312.f);
    //test odbicia od krawędzi, przesuwamy paletkę za granicę ściany i wywołujemy odbicie
    for (int i=0; i<50; i++) p.moveLeft();
    p.clampToBounds(800.f);
    assert(p.getX() == 50.f); //połowa szerokości, to 50
}

void testKolizja(){ //sprawdzenie kolizji piłki i paletki
    Paletka p(400.f, 500.f, 10.f, 100.f, 20.f);
    // Piłka tuż nad paletką, lecąca w dół z prędkością 5
    Pilka pilka(400.f, 485.f, 0.f, 5.f, 8.f);
    bool trafienie = pilka.collidePaddle(p);
    assert(trafienie == true);
    assert(pilka.getVy() < 0.f); //piłka porusza się w górę
}

void testStone(){
    Stone s({0.f,0.f},{10.f,10.f}, 2); //bloczek o wymiarach 10x10 w pozycji 0,0; 2hp
    assert(!s.isDestroyed()); //sprawdzenie, czy bloczek nie jest zniszczony
    assert(s.getHP() == 2); //sprawdzenie czy ma 2 hp
    //symulacja kolejnych trafień
    s.trafienie();
    assert(!s.isDestroyed());
    assert(s.getHP() == 1);
    s.trafienie();
    assert(s.isDestroyed());
    assert(s.getHP() == 0);
}


int main(){
    testPaletka();
    testKolizja();
    testStone();
    std::cout << "Nie znaleziono bledow!\n";
    return 0;
}