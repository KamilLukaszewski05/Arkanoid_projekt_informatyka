# Arkanoid (C++ / SFML 3.1.0)

Klasyczna gra zręcznościowa **Arkanoid** zrealizowana w języku C++ z wykorzystaniem biblioteki graficznej **SFML 3.1.0**.
<img width="1917" height="1136" alt="image" src="https://github.com/user-attachments/assets/023f5384-1091-45ce-97e1-1ccd5f42acc4" />

---

## Główne funkcjonalności

* **Rozgrywka:** sterowanie paletką, fizyka odbić piłki od ścian, paletki oraz cegiełek z uwzględnieniem kierunku kolizji.
* **System wytrzymałości bloków (HP):** cegiełki posiadają określoną liczbę punktów życia, zmieniają stan po trafieniu i znikają po zniszczeniu.
* **Różne funkcje programu** płynne przełączanie między ekranem **Menu**, **Rozgrywką**, **Wczytaniem zapisanej gry**, **Tabelą wyników** oraz wyjściem z programu.
* **Zapis i wczytywanie stanu gry:** zapisywanie bieżącej pozycji paletki, położenia i prędkości piłki oraz układu pozostałych cegiełek do pliku tekstowego (`zapis.txt`) i ich odtwarzanie z poziomu menu.
* **Zapis ostatnich wyników:** automatyczne dopisywanie zdobytych punktów do pliku `wyniki.txt` i ich prezentacja w menu.
* **Testy jednostkowe w izolacji:** możliwość automatycznego przetestowania logiki klas (`Paletka`, `Pilka`, `Stone`, `Gamestate`) bez otwierania okna graficznego.

---

## Architektura projektu

Kod źródłowy został podzielony na niezależne moduły (pliki nagłówkowe `.h` oraz źródłowe `.cpp`):

| Plik | Odpowiedzialność |
| :--- | :--- |
| `main.cpp` | Zarządzanie oknem `sf::RenderWindow`, zegarem klatek (`dt`), obsługą zdarzeń oraz maszyną stanów aplikacji. |
| `game.h` / `game.cpp` | Główna logika rozgrywki: aktualizacja fizyki, wykrywanie kolizji, resetowanie planszy oraz renderowanie na `sf::RenderTarget`. |
| `paletka.h` / `paletka.cpp` | Reprezentacja paletki gracza, ruch poziomy oraz ograniczanie pozycji do krawędzi ekranu. |
| `pilka.h` / `pilka.cpp` | Ruch piłki, zmiana wektora prędkości oraz detekcja kolizji ze ścianami, paletką i blokami. |
| `stone.h` / `stone.cpp` | Reprezentacja pojedynczej cegiełki (dziedziczenie po `sf::RectangleShape`), zarządzanie punktami życia (HP) i stanem zniszczenia. |
| `menu.h` / `menu.cpp` | Interfejs menu głównego, nawigacja klawiaturą oraz obsługa wyboru opcji (*Nowa gra*, *Wczytaj grę*, *Ostatnie wyniki*, *Wyjście*). |
| `gamestate.h` / `gamestate.cpp` | Kontener danych stanu gry (`BlockData`), przechwytywanie stanu rozgrywki (`capture`), zapis (`saveToFile`), odczyt (`loadFromFile`) oraz przywracanie stanu (`apply`). |
| `testy.cpp` | Niezależny zestaw automatycznych testów jednostkowych opartych na `<cassert>`. |

---

## Sterowanie

### W Menu głównym
* **Strzałka w górę / W** – wybór poprzedniej opcji
* **Strzałka w dół / S** – wybór następnej opcji
* **Enter** – zatwierdzenie wybranej pozycji

### W trakcie rozgrywki
* **Strzałka w lewo / A** – ruch paletki w lewo
* **Strzałka w prawo / D** – ruch paletki w prawo
* **F5** – szybki zapis aktualnego stanu gry do pliku `zapis.txt`
* **Escape** – powrót do menu głównego

---

---

## Wymagania i kompilacja

### Wymagania
* Kompilator C++ wspierający standard **C++17** lub nowszy (np. **MinGW-w64 / g++**)
* Biblioteka **SFML 3.1.0**
* Plik czcionki `arial.ttf` oraz wymagane biblioteki dynamiczne (`.dll` z SFML 3 oraz MinGW) w katalogu z plikiem wykonywalnym

### Uruchomienie gry
Projekt zawiera skrypt automatyzujący kompilację i uruchomienie aplikacji:
```bat
run.bat
```

### Uruchomienie testów jednostkowych
Testy można skompilować i uruchomić niezależnie od głównego okna gry za pomocą skryptu:
```bat
run_tests.bat
```
