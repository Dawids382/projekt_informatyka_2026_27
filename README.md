# projekt_informatyka_2026_27

Autor:[Dawid Szmytkowski]
Laboratorium informatyki 2026/27

# Projekt - gra arkanoid stworzona na podstawie zagadnień z zajęć projektowych i z pomocą biblioteki graficznej SFML 3

## Funkcjonalności
- **Menu główne** z możliwością wyboru opcji (`Nowa gra`, `Wczytaj gre`, `Wyniki`, `Wyjscie`).
- **Rozgrywka** z paletką, piłką, kolizjami oraz blokami o różnej wytrzymałości (HP oznaczane kolorem).
- **Zapis i odczyt stanu gry** (`zapis.txt`) – zapis pozycji paletki, piłki (wraz z wektorem prędkości) oraz pozostałych bloków.
- **Tabela wyników** (`wyniki.txt`) – zliczanie punktów i wyświetlanie Top 5 najlepszych wyników.

## Wymagania
- Kompilator C++ obsługujący standard **C++17** (np. `clang++` lub `g++`)
- Biblioteka **SFML 3** (moduły `graphics`, `window`, `system`)
- Czcionka systemowa Arial (`/System/Library/Fonts/Supplemental/Arial.ttf` na macOS) lub własny plik `.ttf` po zmianie ścieżki w `Menu.h` i `Wyniki.h`

## Kompilacja i uruchomienie

### macOS (Homebrew)
```bash
clang++ -std=c++17 main.cpp Game.cpp -o main -I/opt/homebrew/include -L/opt/homebrew/lib -lsfml-graphics -lsfml-window -lsfml-system
./main
```

## Sterowanie
- **W menu:**
  - `Strzałka w górę` / `Strzałka w dół` – nawigacja
  - `Enter` – zatwierdzenie wyboru
- **W trakcie gry:**
  - `A` / `D` lub `Strzałka w lewo` / `Strzałka w prawo` – ruch paletką
  - `F5` – zapisanie aktualnego stanu gry do pliku `zapis.txt`
  - `Escape` – powrót do menu głównego
- **W wynikach:**
  - `Escape` – powrót do menu głównego

## Struktura plików
- `main.cpp` – punkt wejścia aplikacji
- `App.h` – główna pętla programu, okno oraz maszyna stanów (`Menu`, `Playing`, `Scores`, `Exiting`)
- `Game.h` / `Game.cpp` – logika rozgrywki, generowanie poziomu, kolizje i punktacja
- `GameState.h` – zapisywanie i odczytywanie stanu gry do/z pliku tekstowego
- `Menu.h` – obsługa i rysowanie menu głównego
- `Wyniki.h` – wczytywanie i wyświetlanie najlepszych wyników
- `Paletka.h` – klasa paletki gracza
- `Pilka.h` – klasa piłki i logika odbić
- `Stone.h` – klasa bloku z punktami życia (HP)
