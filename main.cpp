#include "game.h"
#include "gamestate.h"
#include "menu.h"
#include <iostream>

enum class GameState {Menu, Playing, Scores, Exiting};

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);
    Menu menu(window.getSize().x, window.getSize().y);
    Game game; // Załaduje bloki, paletkę itp.
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;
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
                    case GameState::Menu:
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
                            currentState = GameState::Playing;
                        }
                            
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
                        {
                            std::cout << "Najlepsze wyniki..." << std::endl;
                            currentState = GameState::Scores;
                        }
                            
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
                        {
                            std::cout << "Koniec gry..." << std::endl;
                            currentState = GameState::Exiting;
                        }
                        break;
                    case GameState::Playing:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                            {
                                std::cout << "Powrot do menu..." << std::endl;
                                currentState = GameState::Menu;
                            }
                        break;
                    case GameState::Scores:
                           if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                            {
                                std::cout << "Powrót do menu..." << std::endl;
                                currentState = GameState::Menu;
                            }
                        break;
                    case GameState::Exiting:
                            break;
                    

                    }		
				}	
			}
            switch (currentState){
                case GameState::Menu:
                    break;
                case GameState::Playing:
                    game.update(dt);
                    if (game.getisGameOver() == true) { currentState = GameState::Menu; }
                    break;
                case GameState::Scores:
                    break;
                case GameState::Exiting:
                    window.close();
                    break;    
            }
            window.clear();
            if (currentState == GameState::Menu)
                menu.draw(window);
            else if (currentState == GameState::Playing)
                game.render(window);
            window.display();			
		}
        return 0;
    }

		
		
    

    
