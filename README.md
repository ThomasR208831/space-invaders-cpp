# Space Invaders – C++ (Etap I)

Prosta gra zręcznościowa zrealizowana w języku C++ przy użyciu biblioteki SFML 3.1.0 w ramach Etapu I projektu z informatyki (programowanie obiektowe).

## Wykorzystane narzędzia
* **Język:** C++17
* **Biblioteka graficzna:** SFML 3.1.0
* **Kompilator / środowisko:** MinGW-w64 (g++) / Visual Studio Code

## Architektura projektu
Logika gry została oddzielona od warstwy graficznej SFML:
* `main.cpp` – punkt wejścia programu (uruchamia klasę `Application`).
* `Player.h / .cpp` – model statku gracza (ruch, blokada na krawędziach, życia) bez zależności od SFML.
* `Bullet.h / .cpp` – pocisk obsługujący lot gracza i przeciwników (rozróżniany na podstawie kierunku prędkości `speedY`) bez zależności od SFML.
* `Enemy.h / .cpp` – pojedynczy przeciwnik (pozycja, punkty życia, wartość punktowa) bez zależności od SFML.
* `Game.h / .cpp` – logika rozgrywki (fale wrogów, cooldown strzału, ostrzał przeciwników, kolizje AABB, usuwanie nieaktywnych obiektów, punktacja, reset) bez zależności od SFML.
* `Application.h / .cpp` – jedyna warstwa używająca SFML (okno, pętla gry, obsługa klawiatury, rysowanie obiektów).
* `tests/tests.cpp` – automatyczne testy jednostkowe klas logiki oparte na `assert`, uruchamiane w konsoli bez okna graficznego.

## Sterowanie
* **Lewo / Prawo** (lub **A / D**) – ruch statku
* **Spacja** – strzał
* **R** – restart gry po wygranej lub przegranej

## Uruchomienie gry i testów
* **Gra:** kompilacja plików `*.cpp` z katalogu głównego ze standardem `-std=c++17` i podpiętym SFML 3.1.0 (`sfml-graphics`, `sfml-window`, `sfml-system`).
* **Testy jednostkowe (bez SFML):**
  ```powershell
  g++ -std=c++17 tests/tests.cpp Player.cpp Bullet.cpp Enemy.cpp Game.cpp -o tests.exe
  ./tests.exe