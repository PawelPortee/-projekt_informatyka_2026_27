#pragma once

#include <SFML/Graphics.hpp>
#include <list>
#include <vector>

#include "Cywil.h"
#include "Smok.h"
#include "klocek.h"

class Game
{
    const int m_szerokosc = 1200;
    const int m_wysokosc = 900;

    sf::Texture m_kolekcja;
    std::list<sf::Texture> m_teksturyCywili;
    std::vector<Cywil> m_cywile;
    std::vector<Klocek> m_bloki;
    Smok m_smok;
    sf::Font m_font;
    sf::Clock m_zegarCywili;
    int m_wynik = 0;

public:
    Game();

    void start();
    void update();
    void render(sf::RenderTarget &target);
};
Game::Game()
    : m_bloki{
          Klocek(300.f, 250.f, 220.f, 80.f),
          Klocek(900.f, 250.f, 100.f, 220.f),
          Klocek(350.f, 700.f, 280.f, 100.f),
          Klocek(900.f, 680.f, 180.f, 140.f)},
      m_smok("Smuk.png")
{
    if (!m_kolekcja.loadFromFile("roguelikeChar_transparent.png"))
        throw std::runtime_error("Nie mozna zaladowac roguelikeChar_transparent.png");
    if (!m_font.openFromFile("arial.ttf"))
        throw std::runtime_error("Nie mozna zaladowac arial.ttf");

    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

void Game::start()
{
    m_zegarCywili.restart();
}

void Game::update()
{
    if (m_zegarCywili.getElapsedTime().asSeconds() >= 5.f)
    {
        Cywil::dodajcywila(
            m_cywile, m_teksturyCywili, m_kolekcja, m_szerokosc, m_wysokosc);
        m_zegarCywili.restart();
    }

    for (Cywil &cywil : m_cywile)
    {
        cywil.ruch();
        cywil.collidewalls(
            static_cast<float>(m_szerokosc),
            static_cast<float>(m_wysokosc));

        for (const Klocek &blok : m_bloki)
            cywil.collideObstacle(blok.getBounds());
    }

    const float predkoscSmoka = 2.f;
    float dx = 0.f;
    float dy = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        dx -= predkoscSmoka;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        dx += predkoscSmoka;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        dy -= predkoscSmoka;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        dy += predkoscSmoka;

    if (dx != 0.f && dy != 0.f)
    {
        dx *= 0.7071f;
        dy *= 0.7071f;
    }

    if (dx != 0.f || dy != 0.f)
        m_smok.ruch(dx, dy, m_bloki);

    m_smok.ograniczDoScian(
        static_cast<float>(m_szerokosc),
        static_cast<float>(m_wysokosc));

    m_wynik += m_smok.zjadaCywili(m_cywile);
}

void Game::render(sf::RenderTarget &target)
{
    for (const Klocek &blok : m_bloki)
        blok.draw(target);

    for (const Cywil &cywil : m_cywile)
        cywil.draw(target);

    m_smok.draw(target);

    sf::Text tekstWyniku(
        m_font, "Wynik: " + std::to_string(m_wynik), 30);
    const sf::FloatRect granice = tekstWyniku.getGlobalBounds();
    tekstWyniku.setPosition({
        static_cast<float>(m_szerokosc) - granice.size.x - 20.f,
        20.f});
    target.draw(tekstWyniku);
}

