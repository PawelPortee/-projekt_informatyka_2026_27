#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdlib>
#include <vector>

class Cywil
{
    float x, y;
    float vx, vy;
    bool zywy = true;
    sf::Sprite wyglad;

public:
    Cywil(float startX, float startY, float startVx, float startVy, const sf::Texture &gotowaTekstura);

    static void dodajcywila(std::vector<Cywil> &cywile, std::list<sf::Texture> &tekstury, const sf::Texture &kolekcja, int szerokosc,int wysokosc);

    void ruch();
    bool czyzywy();
    void Testzjadania();

    void collidewalls(float width, float height);
    float GetX() const;
    float GetY() const;
    float Getvx() const;
    float Getvy() const;
    bool collideObstacle(const sf::FloatRect &przeszkoda);
    bool zostalZjedzony(const sf::FloatRect &graniceSmoka);
    void draw(sf::RenderTarget &target) const;
};
 sf::Texture tworzenieteksturycywila(const sf::Texture &Kolekcja, int koszulkax, int koszukay, int wlosyx, int wlosyy, int spodnie, int buty)
{
    sf::RenderTexture cywil({16, 16});

    cywil.clear(sf::Color::Transparent);

    sf::Sprite KawalekCiala(Kolekcja);
    KawalekCiala.setTextureRect(sf::IntRect({0, 0}, {16, 16}));
    cywil.draw(KawalekCiala);
    KawalekCiala.setTextureRect(sf::IntRect({51, spodnie * 17-17}, {16, 16}));
    cywil.draw(KawalekCiala);
    KawalekCiala.setTextureRect(sf::IntRect({68 , buty*17-17}, {16, 16}));
    cywil.draw(KawalekCiala);
    KawalekCiala.setTextureRect(sf::IntRect({koszulkax * 17 + 85, koszukay * 17-17}, {16, 16}));
    cywil.draw(KawalekCiala);
    KawalekCiala.setTextureRect(sf::IntRect({wlosyx * 17 + 306, wlosyy * 17 - 17}, {16, 16}));
    cywil.draw(KawalekCiala);
    
    cywil.display();
     sf::Texture wynik(cywil.getTexture());
     wynik.setSmooth(false);
     return wynik;
};

void Cywil::dodajcywila(std::vector<Cywil> &cywile, std::list<sf::Texture> &tekstury, const sf::Texture &kolekcja, int szerokosc, int wysokosc)
{
    const int strona = std::rand() % 4;
    const int koszulkax = std::rand() % 12;
    const int koszukay = std::rand() % 10;
    const int wlosyx = std::rand() % 8;
    const int wlosyy = std::rand() % 8;
    const int spodnie = std::rand() % 10;
    const int buty = std::rand() % 10;

    float x = 0.f;
    float y = 0.f;
    const int kierunek = std::rand() % 4;
    const float predkosc = static_cast<float>((std::rand() % 3) + 1);
    float vx = 0.f;
    float vy = 0.f;

    switch (kierunek)
    {
    case 0:
        vx = predkosc;
        vy = predkosc;
        break;
    case 1:
        vx = -predkosc;
        vy = -predkosc;
        break;
    case 2:
        vy = predkosc;
        vx = predkosc;
        break;
    case 3:
        vy = -predkosc;
        vx = predkosc;
        break;
    }

    switch (strona)
    {
    case 0:
        x = 0.f;
        y = static_cast<float>(std::rand() % wysokosc);
        break;
    case 1:
        x = static_cast<float>(szerokosc - 32);
        y = static_cast<float>(std::rand() % wysokosc);
        break;
    case 2:
        x = static_cast<float>(std::rand() % szerokosc);
        y = 0.f;
        break;
    case 3:
        y = static_cast<float>(wysokosc - 32);
        x = static_cast<float>(std::rand() % szerokosc);
        break;
    }

    tekstury.push_back(tworzenieteksturycywila(
        kolekcja, koszulkax, koszukay, wlosyx, wlosyy, spodnie, buty));
    cywile.emplace_back(x, y, vx, vy, tekstury.back());
}

Cywil::Cywil(float startX, float startY, float startVx, float startVy, const sf::Texture &gotowaTekstura)
    : x(startX), y(startY), vx(startVx), vy(startVy), wyglad(gotowaTekstura)
{
    wyglad.setPosition({x, y});
    wyglad.setScale({2.f, 2.f});
};

void Cywil::ruch()
{
    x += vx;
    y += vy;
    wyglad.setPosition({x, y});
};

bool Cywil::collideObstacle(const sf::FloatRect &przeszkoda)
{
    sf::FloatRect cywilBounds = wyglad.getGlobalBounds();

    if (cywilBounds.position.x < przeszkoda.position.x + przeszkoda.size.x &&
        cywilBounds.position.x + cywilBounds.size.x > przeszkoda.position.x &&
        cywilBounds.position.y < przeszkoda.position.y + przeszkoda.size.y &&
        cywilBounds.position.y + cywilBounds.size.y > przeszkoda.position.y)
    {
        float nakladanieX =
            std::min(cywilBounds.position.x + cywilBounds.size.x,
                     przeszkoda.position.x + przeszkoda.size.x) -
            std::max(cywilBounds.position.x, przeszkoda.position.x);
        float nakladanieY =
            std::min(cywilBounds.position.y + cywilBounds.size.y,
                     przeszkoda.position.y + przeszkoda.size.y) -
            std::max(cywilBounds.position.y, przeszkoda.position.y);

        if (nakladanieX < nakladanieY)
        {
            if (cywilBounds.position.x + cywilBounds.size.x / 2.f <
                przeszkoda.position.x + przeszkoda.size.x / 2.f)
            {
                x -= nakladanieX;
                vx = -std::abs(vx);
            }
            else
            {
                x += nakladanieX;
                vx = std::abs(vx);
            }
        }
        else
        {
            if (cywilBounds.position.y + cywilBounds.size.y / 2.f <
                przeszkoda.position.y + przeszkoda.size.y / 2.f)
            {
                y -= nakladanieY;
                vy = -std::abs(vy);
            }
            else
            {
                y += nakladanieY;
                vy = std::abs(vy);
            }
        }

        wyglad.setPosition({x, y});
        return true;
    }

    return false;
}

bool Cywil::zostalZjedzony(const sf::FloatRect &graniceSmoka)
{
    sf::FloatRect graniceCywila = wyglad.getGlobalBounds();

    if (zywy &&
        graniceSmoka.position.x < graniceCywila.position.x + graniceCywila.size.x &&
        graniceSmoka.position.x + graniceSmoka.size.x > graniceCywila.position.x &&
        graniceSmoka.position.y < graniceCywila.position.y + graniceCywila.size.y &&
        graniceSmoka.position.y + graniceSmoka.size.y > graniceCywila.position.y)
    {
        zywy = false;
        return true;
    }

    return false;
}

void Cywil::collidewalls(float width, float height)
{
    if (x < 0)
    {
        x = 0;
        vx = -vx;
    }
    else if (x + 16 * 2 > width)
    {
        x = width - 16 * 2;
        vx = -vx;
    }
    if (y < 0)
    {
        y = 0;
        vy = -vy;
    }
    else if (y + 16 * 2 > height)
    {
        y = height - 16 * 2;
        vy = -vy;
    }
};

 float Cywil::GetX() const { return x; }
    float Cywil::GetY() const { return y; }
    float Cywil::Getvx() const { return vx; }
    float Cywil::Getvy() const { return vy; }

void Cywil::draw(sf::RenderTarget &target) const
{
    if (zywy)
        target.draw(wyglad);
};
