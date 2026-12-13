#include <SFML/Graphics.hpp>
#include <string>

class Wynik
{
    int wynik = 0;
    sf::Text tekst;
    float szerokoscOkna;

    void ustawPozycje()
    {
        const sf::FloatRect granice = tekst.getGlobalBounds();
        tekst.setPosition({szerokoscOkna - granice.size.x - 20.f, 20.f});
    }

public:
    Wynik(const sf::Font &font, float szerokosc)
        : tekst(font, "Wynik: " + std::to_string(wynik), 30),
          szerokoscOkna(szerokosc)
    {
        tekst.setFillColor(sf::Color::White);
        ustawPozycje();
    }

    void draw(sf::RenderTarget &target) const
    {
        target.draw(tekst);
    }
    void dodaj(int ile)
    {
        wynik += ile;
        tekst.setString("Wynik: " + std::to_string(wynik));
        ustawPozycje();
    }
};