#include "game.h"
#include "Gamestate.h"
#include "menu.h"
#include <iostream>
#include <fstream>

enum class AppState {Menu, Playing, Scores, Exiting}; //tryby aplikacji

void saveScore(int score){ //funkcja zapisywania wyniku
    std::ofstream file("wyniki.txt", std::ios::app);
    if (file.is_open()){
        file << score << "\n";
        file.close();
    }
}


int main() {
    //deklaracja okna, limitu klatek, obiektów klas Menu, Game, Appstate, timera, listy wyników oraz czcionki
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);
    Menu menu(window.getSize().x, window.getSize().y);
    Game game; // Załaduje bloki, paletkę itp.
    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;
    float endTimer = 0.0;
    std::vector<int> scoresList;
    sf::Font scoresFont;
    if (!scoresFont.openFromFile("arial.ttf")) { //zabezpieczenie w przypadku błędu pliku arial.ttf
        std::cerr << "Blad ladowania czcionki arial.ttf\n";
    }
    while (window.isOpen()){
        sf::Time dt = deltaClock.restart();
        while (const std::optional event = window.pollEvent()) //sprawdzanie zdarzeń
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
                            scoresList.clear();
                            std::ifstream file("wyniki.txt");
                            int score;
                            while (file >> score){
                                scoresList.push_back(score);
                            }
                            file.close();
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
            switch (currentState){ //zdarzenia nie będące wciśnięciem przycisku: koniec gry
                case AppState::Menu:
                    break;
                case AppState::Playing:
                    game.update(dt);
                    if (game.getisGameOver() || game.isWin()) {
                        endTimer += dt.asSeconds();
                        if (endTimer >= 2.0){
                            saveScore(game.getScore());
                            endTimer = 0.0;
                            currentState = AppState::Menu;
                        }
                    }
                    break;
                case AppState::Scores:{
                    break;
                }
                case AppState::Exiting:
                    window.close();
                    break;    
            }
            window.clear();
            //renderowanie obiektów w oknach aplikacji
            if (currentState == AppState::Menu)
                menu.draw(window);
            else if (currentState == AppState::Playing)
                game.render(window);
            else if (currentState == AppState::Scores){
                sf::Text title(scoresFont, "OSTATNIE WYNIKI", 32);
                title.setFillColor(sf::Color::Yellow);
                title.setPosition({150.f, 50.f});
                window.draw(title);

                int startIndeks = std::max(0, static_cast<int>(scoresList.size()) - 10); //max, bo jakby było mniej niż 10 gier, to zaczynamy
                //od 0, a static_cast robi z size_t int
                int wiersz = 0;
                for (int i = startIndeks; i < static_cast<int>(scoresList.size()); i++){
                    sf::Text line(scoresFont, std::to_string(i + 1) + ". " + std::to_string(scoresList[i]) + " pkt", 28);
                    //to_string robi z int string
                    line.setFillColor(sf::Color::White);
                    line.setPosition({250.f, 530.f - wiersz * 40.f});
                    window.draw(line);
                    wiersz++;
                }
            }

            window.display(); //wyświetlenie			
		}
        return 0;
    }

		
		
    

    
