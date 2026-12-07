#include "game.h"
#include "Gamestate.h"
#include "menu.h"
#include <iostream>

enum class AppState {Menu, Playing, Scores, Exiting};

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);
    Menu menu(window.getSize().x, window.getSize().y);
    Game game; // Załaduje bloki, paletkę itp.
    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;
    float endTimer = 0.0;
    while (window.isOpen()){
        sf::Time dt = deltaClock.restart();
        while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
			//jezeli nacisnieto jakikolwiek przycisk
			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{//obsluga menu z poziomu klawiszy (strzalki)
				
				switch (currentState) {
                    case AppState::Menu:
                        //uruchamianie procedur na skutek wyboru menu (wybor poziomu menu to ENTER))
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Up){
                            menu.przesunG();
                        }
                            
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Down){
                            menu.przesunD();
                        }
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0)
                        {   
                            game.reset();
                            std::cout << "Uruchamiam gre..." << std::endl;
                            currentState = AppState::Playing;
                        }
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
                        {
                            Gamestate stan;
                            if(stan.loadFromFile("zapis.txt")){
                                game.applyState(stan);
                                std::cout << "Gra wczytana...\n";
                                currentState = AppState::Playing;
                            }
                            else{
                                std::cout << "Blad wczytywania...";
                            }
                        }  
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
                        {
                            std::cout << "Najlepsze wyniki..." << std::endl;
                            currentState = AppState::Scores;
                        }
                            
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 3)
                        {
                            std::cout << "Koniec gry..." << std::endl;
                            currentState = AppState::Exiting;
                        }
                        break;
                    case AppState::Playing:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                            {
                                std::cout << "Powrot do menu..." << std::endl;
                                currentState = AppState::Menu;
                            }
                        if (keyPressed->scancode == sf::Keyboard::Scancode::F5){
                            Gamestate zapis = game.createSnapshot();
                            bool czyZapisano = zapis.saveToFile("zapis.txt");
                            if (czyZapisano){
                                std::cout << "Gra zapisana!\n";
                            }
                            else{
                                std::cout << "Blad zapisu gry!\n";
                            }
                        }
                        break;
                    case AppState::Scores:
                           if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                            {
                                std::cout << "Powrot do menu..." << std::endl;
                                currentState = AppState::Menu;
                            }
                        break;
                    case AppState::Exiting:
                            break;
                    

                    }		
				}	
			}
            switch (currentState){
                case AppState::Menu:
                    break;
                case AppState::Playing:
                    game.update(dt);
                    if (game.getisGameOver() || game.isWin()) {
                        endTimer += dt.asSeconds();
                        if (endTimer >= 2.0){
                            endTimer = 0.0;
                            currentState = AppState::Menu;
                        }
                    }
                    break;
                case AppState::Scores:
                    break;
                case AppState::Exiting:
                    window.close();
                    break;    
            }
            window.clear();
            if (currentState == AppState::Menu)
                menu.draw(window);
            else if (currentState == AppState::Playing)
                game.render(window);
            window.display();			
		}
        return 0;
    }

		
		
    

    
