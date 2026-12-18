# Ciekawe błędy

## 1. Wszystkie pociski lecą tam, gdzie patrzy gracz

**Data:** 2026-12-18
**Plik:** `src/main.cpp`
**Status:** naprawione

### Objaw

Po obrocie gracza skręcają też pociski, które zostały wystrzelone wcześniej.
Wyglądają jak zdalnie sterowane, zamiast lecieć prosto.

### Kod z błędem

```cpp
for (auto &p : pociski)
{
    p.ruch(jedyny.kierunek(7.f));
}
```

### Przyczyna

`jedyny.kierunek(7.f)` liczy kierunek z **aktualnego** obrotu gracza, a pętla
wykonuje się w każdej klatce. Każdy pocisk dostaje więc ten sam kierunek: ten,
w którym gracz patrzy teraz, a nie ten z chwili strzału.

Pocisk nie mógł lecieć inaczej, bo sam nie znał swojego kierunku. Konstruktor
`Pocisk(sf::Vector2f pozycja)` przyjmował tylko pozycję.

### Kod po naprawie

```cpp
class Pocisk
{
public:
    sf::CircleShape wielkosc;
    sf::Vector2f predkosc;
    Pocisk(sf::Vector2f pozycja, sf::Vector2f kierunek) : wielkosc({5.f}), predkosc({kierunek})
    {
        wielkosc.setFillColor(sf::Color::Red);
        wielkosc.setPosition(pozycja);
        sf::FloatRect w = wielkosc.getLocalBounds();
        wielkosc.setOrigin(sf::Vector2(w.position + w.size / 2.f));
    }
    void ruch()
    {
        wielkosc.move(predkosc);
    }
    // ...
};
```

Strzał:

```cpp
pociski.emplace_back(jedyny.wylot(y),jedyny.kierunek(14.f));
```

Ruch w każdej klatce:

```cpp
for (auto &p : pociski)
{
    p.ruch();
}
```

### Wniosek

Jeśli wartość ma pochodzić z konkretnej chwili, obiekt musi ją sobie zapisać.
Pobierana co klatkę z innego obiektu zmienia się razem z nim.
