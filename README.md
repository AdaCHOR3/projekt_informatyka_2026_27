# Arkanoid

Klasyczna gra zręcznościowa typu Arkanoid napisana w C++17 z użyciem biblioteki SFML 3.1. Odbijasz piłkę paletką i rozbijasz klocki.

## Zasady gry

- Na planszy są 42 klocki (7 wierszy po 6).
- Kolor klocka oznacza, ile trafień jeszcze wytrzyma:

| Kolor     | Trafienia | Wiersze na starcie (od góry) |
|-----------|-----------|------------------------------|
| Niebieski | 3         | 1                            |
| Żółty     | 2         | 2–3                          |
| Czerwony  | 1         | 4–7                          |

- Wygrywasz po zniszczeniu wszystkich klocków.
- Przegrywasz, gdy piłka spadnie poniżej dolnej krawędzi okna. Masz jedno życie.
- Po zakończeniu gry wracasz do menu, a informacja o wyniku pojawia się w konsoli.

## Sterowanie

### Menu

| Klawisz    | Działanie         |
|------------|-------------------|
| `↑` / `W`  | Poprzednia opcja  |
| `↓` / `S`  | Następna opcja    |
| `Enter`    | Zatwierdzenie     |

Dostępne opcje: **Nowa gra**, **Wczytaj gre**, **Wyjscie**.

### W trakcie gry

| Klawisz   | Działanie                                  |
|-----------|--------------------------------------------|
| `←` / `A` | Ruch paletki w lewo                        |
| `→` / `D` | Ruch paletki w prawo                       |
| `F5`      | Zapis stanu gry do pliku `savegame.txt`    |
| `P`       | Wypisanie aktualnego stanu gry w konsoli   |
| `Esc`     | Powrót do menu                             |

Przed wyjściem do menu zapisz grę klawiszem `F5`, jeśli chcesz do niej wrócić. Zapisany stan przywrócisz opcją **Wczytaj gre**.

## Uruchomienie

### Wymagania

- CMake 3.24 lub nowszy
- Kompilator obsługujący C++17 (np. Visual Studio lub MinGW)
- Git i połączenie z internetem przy pierwszej konfiguracji (CMake sam pobiera SFML i Catch2)
- Czcionka w pliku `assets/arial.ttf`

### Budowanie

W głównym katalogu projektu:

```bash
cmake -S . -B build
cmake --build build
```

Pierwsze budowanie trwa dłużej, ponieważ kompilowane są również pobrane biblioteki.

### Start gry

Grę uruchamiaj z głównego katalogu projektu, ponieważ ścieżki do czcionki i zapisu są względne.

```powershell
# Visual Studio
.\build\Debug\arkanoid.exe

# MinGW / Ninja
.\build\arkanoid.exe
```

## Testy jednostkowe

Testy korzystają z biblioteki Catch2 i obejmują paletkę, piłkę, klocki, stan gry (w tym zapis i odczyt z pliku) oraz logikę rozgrywki.

Po zbudowaniu projektu uruchom:

```bash
ctest --test-dir build --output-on-failure
```

Przy generatorze Visual Studio trzeba dodatkowo wskazać konfigurację:

```bash
ctest --test-dir build --output-on-failure -C Debug
```

## Struktura projektu

```
.
├── CMakeLists.txt
├── main.cpp            # okno, pętla główna, obsługa klawiszy
├── menu.cpp/.hpp       # menu główne
├── game.cpp/.hpp       # logika rozgrywki
├── GameState.cpp/.hpp  # zapis i wczytywanie stanu gry
├── paletka.cpp/.hpp    # paletka
├── pilka.cpp/.hpp      # piłka
├── stone.cpp/.hpp      # klocki
├── assets/
│   └── arial.ttf
└── tests/              # testy jednostkowe (test_*.cpp)
```
