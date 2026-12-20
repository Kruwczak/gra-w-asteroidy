#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <random>

#define ILOSC 8

enum class Ekran
{
    Menu,
    Info,
    Gra
};

class Gracz
{
private:
    sf::RectangleShape cialo;
    sf::RectangleShape niecialo;
    sf::Clock zegar;
    sf::Clock czasodrodzenie;
    unsigned int punkty = 0;

public:
    bool trafiony = false;
    bool czasod = true;
    Gracz(float x, float y, sf::Color color) : cialo({50.f, 50.f}), niecialo({5.f, 5.f})
    {
        cialo.setFillColor(color);
        cialo.setPosition(sf::Vector2f(x, y));
        niecialo.setPosition(sf::Vector2f(cialo.getPosition()));
        sf::FloatRect c = cialo.getLocalBounds();
        cialo.setOrigin(sf::Vector2(c.position + c.size / 2.f));
        niecialo.setOrigin(sf::Vector2(c.position - sf::Vector2f(22.5f, 0.f) + c.size / 2.f));
    }
    sf::Vector2f kierunek(float y) const
    {
        return sf::Vector2f(y * sf::Vector2f(1, cialo.getRotation() + sf::degrees(270)));
    }
    sf::Color kolor() {
        return cialo.getFillColor();
    }
    void ruch(float y)
    {
        cialo.move(kierunek(y));
        niecialo.move(kierunek(y));
    }
    sf::Vector2f wylot() const
    {
        return cialo.getPosition() + kierunek(1) * 25.f;
    }
    void obrot(float x)
    {
        cialo.rotate(sf::degrees(x));
        niecialo.rotate(sf::degrees(x));
    }
    sf::Vector2f pozycja() const
    {
        return cialo.getPosition();
    }
    void dodaniepunktow(unsigned int ilosc)
    {
        punkty += ilosc;
    }
    unsigned int ilepunktow() const
    {
        return punkty;
    }
    void odrodzenie()
    {
        if (czasod)
        {
            czasodrodzenie.restart();
            czasod = false;
        }
        if (czasodrodzenie.getElapsedTime() > sf::seconds(5))
        {
            czasod = true;
            cialo.setPosition(sf::Vector2f((float)(std::rand() % 700) + 50.f, (float)(std::rand() % 500) + 50.f));
            niecialo.setPosition(sf::Vector2f(cialo.getPosition()));
            trafiony = false;
            czasodrodzenie.restart();
        }
    }
    bool moznaTrafic() const
    {
        return !trafiony && czasodrodzenie.getElapsedTime() > sf::seconds(2);
    }
    bool strzelanie()
    {
        if (zegar.getElapsedTime() > sf::seconds(0.2))
        {
            zegar.restart();
            return true;
        }
        else
        {
            return false;
        }
    }
    void rysuj(sf::RenderWindow &window)
    {
        if (!moznaTrafic() && czasodrodzenie.getElapsedTime().asMilliseconds() / 100 % 2 == 0)
            return;
        window.draw(cialo);
        window.draw(niecialo);
    }
};
class Pocisk
{
private:
    sf::CircleShape wielkosc;
    sf::Vector2f predkosc;
    int nalezydo;

public:
    bool trafiony = false;
    Pocisk(sf::Vector2f pozycja, sf::Vector2f kierunek, int numer) : wielkosc({5.f}), predkosc({kierunek}), nalezydo(numer)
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
    static void usuwanie(std::vector<Pocisk> &pociski, const sf::RenderWindow &window)
    {
        std::erase_if(pociski, [&window](const Pocisk &p)
                      { return p.wielkosc.getPosition().x < 0 ||
                               p.wielkosc.getPosition().x > window.getView().getSize().x ||
                               p.wielkosc.getPosition().y < 0 ||
                               p.wielkosc.getPosition().y > window.getView().getSize().y; });
    }
    sf::Vector2f pozycja() const
    {
        return wielkosc.getPosition();
    }
    int wlasciciel() const
    {
        return nalezydo;
    }
    void rysuj(sf::RenderWindow &window)
    {
        window.draw(wielkosc);
    }
};

class Asteroida
{
private:
    sf::ConvexShape ksztalt;

public:
    bool trafiony = false;
    Asteroida(float x, float y)
    {
        ksztalt.setPointCount(11);
        ksztalt.setPoint(0, {-6.f, -20.f});
        ksztalt.setPoint(1, {7.f, -19.f});
        ksztalt.setPoint(2, {12.f, -11.f}); // wgniecenie
        ksztalt.setPoint(3, {21.f, -6.f});
        ksztalt.setPoint(4, {18.f, 7.f});
        ksztalt.setPoint(5, {10.f, 11.f}); // wgniecenie
        ksztalt.setPoint(6, {6.f, 20.f});
        ksztalt.setPoint(7, {-8.f, 18.f});
        ksztalt.setPoint(8, {-20.f, 9.f});
        ksztalt.setPoint(9, {-15.f, -2.f}); // wgniecenie
        ksztalt.setPoint(10, {-19.f, -11.f});

        ksztalt.setFillColor(sf::Color::Transparent);
        ksztalt.setOutlineColor(sf::Color::White);
        ksztalt.setOutlineThickness(2.f);
        ksztalt.setPosition(sf::Vector2f(x, y));
    }
    bool nadchodzi(const Asteroida &inna) const
    {
        sf::Vector2 roznica = ksztalt.getPosition() - inna.ksztalt.getPosition();
        return roznica.length() < 48.f;
    }

    sf::Vector2f pozycja() const
    {
        return ksztalt.getPosition();
    }
    void rysuj(sf::RenderWindow &window)
    {

        window.draw(ksztalt);
    }
};

struct Przycisk
{
    sf::RectangleShape cialo;
    sf::Text tekst;
    bool wcisniety = false;

    Przycisk(const sf::Font &font, const std::string &napis, sf::Vector2f pozycja)
        : cialo({200.f, 50.f}), tekst(font, napis, 30u)
    {
        cialo.setFillColor(sf::Color::Green);
        cialo.setPosition(pozycja);

        tekst.setFillColor(sf::Color::Black);
        sf::FloatRect b = tekst.getLocalBounds();
        tekst.setOrigin(b.position + b.size / 2.f);
        tekst.setPosition(pozycja + cialo.getSize() / 2.f);
    }

    bool klikniety(const sf::Event &event, const sf::RenderWindow &window)
    {
        if (const auto *mp = event.getIf<sf::Event::MouseButtonPressed>();
            mp && mp->button == sf::Mouse::Button::Left)
        {
            wcisniety = cialo.getGlobalBounds().contains(window.mapPixelToCoords(mp->position));
        }
        if (const auto *mr = event.getIf<sf::Event::MouseButtonReleased>();
            mr && mr->button == sf::Mouse::Button::Left)
        {
            bool klik = wcisniety && cialo.getGlobalBounds().contains(window.mapPixelToCoords(mr->position));
            wcisniety = false;
            return klik;
        }
        return false;
    }

    void rysuj(sf::RenderWindow &window)
    {
        window.draw(cialo);
        window.draw(tekst);
    }
};

int main()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    sf::RenderWindow window(sf::VideoMode({800u, 600u}), "Asteroidy");
    window.setFramerateLimit(60);
    sf::Font font;
    if (!font.openFromFile("assets/BitcountSingle-VariableFont_CRSV,ELSH,ELXP,slnt,wght.ttf"))
    {
        std::cout << "Failed to load font!" << std::endl;
        return 1;
    }
    sf::Text gra(font, "Granie", 60u);
    gra.setFillColor(sf::Color::Green);
    gra.setPosition(sf::Vector2f(sf::Vector2u(300.f, 20.f)));
    sf::Text informacja(font, "Informacja", 60u);

    informacja.setFillColor(sf::Color::Green);
    informacja.setPosition(sf::Vector2f(sf::Vector2u(250, 20)));
    Przycisk start(font, "START", {300.f, 200.f});
    Przycisk info(font, "INFO", {300.f, 275.f});
    Przycisk wyjdz(font, "WYJDZ", {300.f, 350.f});
    Przycisk wyjdzrog(font, "WYJDZ", {10.f, 540.f});
    Przycisk cofnij(font, "COFNIJ", {590.f, 540.f});
    std::vector<Asteroida> asteroidy;
    std::vector<Gracz> gracze;
    std::vector<Pocisk> pociski;
    Ekran ekran = Ekran::Menu;

    while (asteroidy.size() < ILOSC)
    {
        Asteroida nowa((float)(std::rand() % 700) + 50.f, (float)(std::rand() % 500) + 50.f);
        bool wolne = true;
        for (auto &a : asteroidy)
        {
            if (a.nadchodzi(nowa))
            {
                wolne = false;
                break;
            }
        }
        if (wolne)
        {
            asteroidy.push_back(nowa);
        }
    }
    while (gracze.size() < 2)
    {
        Gracz nowy((float)(std::rand() % 700) + 50.f, (float)(std::rand() % 500) + 50.f, gracze.size() == 0 ? sf::Color(255, 0, 0) : sf::Color(0, 255, 0));
        bool wolne = true;
        for (auto &a : asteroidy)
        {
            if ((nowy.pozycja() - a.pozycja()).length() < 60.f)
            {
                wolne = false;
                break;
            }
        }
        for (auto &g : gracze)
        {
            if ((nowy.pozycja() - g.pozycja()).length() < 72.f)
            {
                wolne = false;
                break;
            }
        }
        if (wolne)
            gracze.push_back(nowy);
    }
    Gracz &jedyny = gracze[0];
    Gracz &drugi = gracze[1];
    std::vector<sf::Text> punkty;
    punkty.reserve(gracze.size());
    for (int i = 0; i < (int)gracze.size(); i++)
    {
        std::string graczjaki = "Gracz " + std::to_string(i + 1) + ": ";
        punkty.emplace_back(font, graczjaki, 20u);
        punkty[i].setFillColor(gracze[i].kolor());
        punkty[i].setPosition(sf::Vector2f(650.f, 20.f * i));
    }
    while (window.isOpen())
    {
        if (ekran == Ekran::Gra)
        {
            if (!jedyny.trafiony)
            {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
                {
                    jedyny.ruch(7);
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
                {
                    jedyny.obrot(-3);
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                {
                    jedyny.ruch(-7);
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
                {
                    jedyny.obrot(3);
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && jedyny.strzelanie())
                {
                    pociski.emplace_back(jedyny.wylot(), jedyny.kierunek(14.f), 0);
                }
            }
            // 2 gracz##################################################################################################
            if (!drugi.trafiony)
            {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
                {
                    drugi.ruch(7);
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
                {
                    drugi.obrot(-3);
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
                {
                    drugi.ruch(-7);
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
                {
                    drugi.obrot(3);
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P) && drugi.strzelanie())
                {
                    pociski.emplace_back(drugi.wylot(), drugi.kierunek(14.f), 1);
                }
            }

            for (auto &p : pociski)
            {
                p.ruch();
                for (auto &a : asteroidy)
                {
                    if ((p.pozycja() - a.pozycja()).length() < 29.f && !a.trafiony && !p.trafiony)
                    {
                        p.trafiony = true;
                        a.trafiony = true;
                        gracze[p.wlasciciel()].dodaniepunktow(100);
                        break;
                    }
                }
                for (auto &g : gracze)
                {
                    if ((p.pozycja() - g.pozycja()).length() < 32.f && !g.trafiony && !p.trafiony)
                    {
                        p.trafiony = true;
                        if (g.moznaTrafic())
                        {
                            g.trafiony = true;
                            gracze[p.wlasciciel()].dodaniepunktow(500);
                        }
                        break;
                    }
                }
                for (auto &p2 : pociski)
                {
                    if ((p.pozycja() - p2.pozycja()).length() < 5.f && &p != &p2 && !p.trafiony && !p2.trafiony)
                    {
                        p.trafiony = true;
                        p2.trafiony = true;
                        break;
                    }
                }
            }
            for (auto &g : gracze)
            {
                for (auto &a : asteroidy)
                {
                    if ((g.pozycja() - a.pozycja()).length() < 45.f && !g.trafiony && !a.trafiony)
                    {
                        if (g.moznaTrafic())
                            g.trafiony = true;
                        a.trafiony = true;
                        g.dodaniepunktow(100);
                        break;
                    }
                }
                for (auto &g2 : gracze)
                {
                    if ((g.pozycja() - g2.pozycja()).length() < 64.f && &g != &g2 && !g.trafiony && !g2.trafiony)
                    {
                        if (g.moznaTrafic())
                        {
                            g.trafiony = true;
                            g2.dodaniepunktow(500);
                        }
                        if (g2.moznaTrafic())
                        {
                            g2.trafiony = true;
                            g.dodaniepunktow(500);
                        }

                        break;
                    }
                }
                if (g.trafiony)
                {
                    g.odrodzenie();
                }
            }

            std::erase_if(asteroidy, [](const Asteroida &a)
                          { return a.trafiony; });
            std::erase_if(pociski, [](const Pocisk &p)
                          { return p.trafiony; });
            Pocisk::usuwanie(pociski, window);
            for (int i = 0; i < (int)punkty.size(); i++)
            {
                std::string napis = "Gracz " + std::to_string(i + 1) + ": " + std::to_string(gracze[i].ilepunktow());
                punkty[i].setString(napis);
            }
        }

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (ekran == Ekran::Menu)
            {
                if (start.klikniety(*event, window))
                {
                    std::cout << "START!" << std::endl;
                    ekran = Ekran::Gra;
                }
                if (info.klikniety(*event, window))
                {
                    std::cout << "INFO!" << std::endl;
                    ekran = Ekran::Info;
                }
                if (wyjdz.klikniety(*event, window))
                    window.close();
            }
            if (ekran == Ekran::Info)
            {
                if (cofnij.klikniety(*event, window))
                {
                    std::cout << "COFNIJ!" << std::endl;
                    ekran = Ekran::Menu;
                }
                if (wyjdzrog.klikniety(*event, window))
                    window.close();
            }
            if (ekran == Ekran::Gra)
            {
                if (cofnij.klikniety(*event, window))
                {
                    std::cout << "COFNIJ!" << std::endl;
                    ekran = Ekran::Menu;
                }
                if (wyjdzrog.klikniety(*event, window))
                    window.close();
            }
        }

        window.clear(sf::Color::Black);
        if (ekran == Ekran::Menu)
        {
            start.rysuj(window);
            info.rysuj(window);
            wyjdz.rysuj(window);
        }
        if (ekran == Ekran::Info)
        {
            cofnij.rysuj(window);
            wyjdzrog.rysuj(window);
            window.draw(informacja);
        }
        if (ekran == Ekran::Gra)
        {
            for (int i = 0; i < (int)punkty.size(); i++)
                window.draw(punkty[i]);
            if (!jedyny.trafiony)
            {
                jedyny.rysuj(window);
            }
            if (!drugi.trafiony)
            {
                drugi.rysuj(window);
            }
            cofnij.rysuj(window);
            wyjdzrog.rysuj(window);
            window.draw(gra);
            
            for (auto &p : pociski)
            {
                p.rysuj(window);
            }
            for (auto &a : asteroidy)
            {
                a.rysuj(window);
            }
        }
        window.display();
    }
    return 0;
}