# Ciekawe błędy

## 1. Wszystkie pociski lecą tam, gdzie patrzy gracz

**Data:** 2026-12-18
**Plik:** `src/main.cpp`
**Status:** do naprawy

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

Pocisk nie może lecieć inaczej, bo sam nie zna swojego kierunku. Konstruktor
`Pocisk(sf::Vector2f pozycja)` przyjmuje tylko pozycję.

### Wskazówka do naprawy

Kierunek trzeba ustalić raz, w chwili strzału, i zapamiętać go w pocisku.
Do przemyślenia:

- jakiego pola brakuje w klasie `Pocisk`?
- skąd konstruktor ma wziąć jego wartość?
- czy `Pocisk::ruch` nadal potrzebuje wtedy parametru?

### Wniosek

Jeśli wartość ma pochodzić z konkretnej chwili, obiekt musi ją sobie zapisać.
Pobierana co klatkę z innego obiektu zmienia się razem z nim.
