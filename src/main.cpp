#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

enum class Ekran
{
    Menu,
    Info,
    Gra
};

struct Przycisk
{
    sf::RectangleShape ksztalt;
    sf::Text tekst;
    bool wcisniety = false;

    Przycisk(const sf::Font &font, const std::string &napis, sf::Vector2f pozycja)
        : ksztalt({200.f, 50.f}), tekst(font, napis, 30u)
    {
        ksztalt.setFillColor(sf::Color::Green);
        ksztalt.setPosition(pozycja);

        tekst.setFillColor(sf::Color::Black);
        sf::FloatRect b = tekst.getLocalBounds();
        tekst.setOrigin(b.position + b.size / 2.f);
        tekst.setPosition(pozycja + ksztalt.getSize() / 2.f);
    }

    bool klikniety(const sf::Event &event)
    {
        if (const auto *mp = event.getIf<sf::Event::MouseButtonPressed>();
            mp && mp->button == sf::Mouse::Button::Left)
        {
            wcisniety = ksztalt.getGlobalBounds().contains(sf::Vector2f(mp->position));
        }
        if (const auto *mr = event.getIf<sf::Event::MouseButtonReleased>();
            mr && mr->button == sf::Mouse::Button::Left)
        {
            bool klik = wcisniety && ksztalt.getGlobalBounds().contains(sf::Vector2f(mr->position));
            wcisniety = false;
            return klik;
        }
        return false;
    }

    void rysuj(sf::RenderWindow &window)
    {
        window.draw(ksztalt);
        window.draw(tekst);
    }
};

int main()
{
    sf::RenderWindow window(sf::VideoMode({800u, 600u}), "Asteroidy");
    sf::Font font;
    if (!font.openFromFile("assets/BitcountSingle-VariableFont_CRSV,ELSH,ELXP,slnt,wght.ttf"))
    {
        std::cout << "Failed to load font!" << std::endl;
        return 1;
    }
    sf::Text gra(font, "Granie", 60u);
    gra.setFillColor(sf::Color::Green); // wypełnij tekst czerwonym kolorem
    gra.setPosition(sf::Vector2f(sf::Vector2u(300.f, 20.f)));
    sf::Text informacja(font, "Informacja", 60u);
    informacja.setFillColor(sf::Color::Green); // wypełnij tekst czerwonym kolorem
    informacja.setPosition(sf::Vector2f(sf::Vector2u(250, 20)));
    Przycisk start(font, "START", {300.f, 200.f});
    Przycisk info(font, "INFO", {300.f, 275.f});
    Przycisk wyjdz(font, "WYJDZ", {300.f, 350.f});
    Przycisk wyjdzrog(font, "WYJDZ", {10.f, 540.f});
    Przycisk cofnij(font, "COFNIJ", {590.f, 540.f});
    Ekran ekran = Ekran::Menu;
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (ekran == Ekran::Menu)
            {
                if (start.klikniety(*event))
                {
                    std::cout << "START!" << std::endl;
                    ekran = Ekran::Gra;
                }
                if (info.klikniety(*event))
                {
                    std::cout << "INFO!" << std::endl;
                    ekran = Ekran::Info;
                }
                if (wyjdz.klikniety(*event))
                    window.close();
            }
            if (ekran == Ekran::Info)
            {
                if (cofnij.klikniety(*event))
                {
                    std::cout << "COFNIJ!" << std::endl;
                    ekran = Ekran::Menu;
                }
                if (wyjdzrog.klikniety(*event))
                    window.close();
            }
            if (ekran == Ekran::Gra)
            {
                if (cofnij.klikniety(*event))
                {
                    std::cout << "COFNIJ!" << std::endl;
                    ekran = Ekran::Menu;
                }
                if (wyjdzrog.klikniety(*event))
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
            cofnij.rysuj(window);
            wyjdzrog.rysuj(window);
            window.draw(gra);
        }
        window.display();
    }
    return 0;
}