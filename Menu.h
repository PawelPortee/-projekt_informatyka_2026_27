#pragma once

#include <SFML/Graphics.hpp>
#include <stdexcept>
#include <string>
#include <vector>

class Menu
{
    sf::Font m_font;
    std::vector<sf::Text> m_items;
    std::size_t m_selectedItem = 0;
    unsigned int m_windowWidth;
    unsigned int m_windowHeight;

public:
    Menu(unsigned int width, unsigned int height)
        : m_windowWidth(width), m_windowHeight(height)
    {
        if (!m_font.openFromFile("arial.ttf") &&
            !m_font.openFromFile("../arial.ttf"))
        {
            throw std::runtime_error(
                "Nie znaleziono czcionki arial.ttf (sprawdzono katalog "
                "roboczy i katalog nadrzedny).");
        }

        const std::vector<std::string> labels = {
            "Nowa gra",
            "Wyniki",
            "Wyjscie"
        };

        for (std::size_t i = 0; i < labels.size(); ++i)
        {
            m_items.emplace_back(m_font, labels[i], 48);
            m_items.back().setPosition({
                static_cast<float>(width) / 2.f - 130.f,
                static_cast<float>(height) / 2.f - 100.f +
                    static_cast<float>(i) * 80.f
            });
        }
    }

    void moveUp()
    {
        m_selectedItem =
            (m_selectedItem + m_items.size() - 1) % m_items.size();
    }

    void moveDown()
    {
        m_selectedItem = (m_selectedItem + 1) % m_items.size();
    }

    std::size_t getSelectedItem() const { return m_selectedItem; }

    void draw(sf::RenderTarget& target)
    {
        for (std::size_t i = 0; i < m_items.size(); ++i)
        {
            m_items[i].setFillColor(
                i == m_selectedItem ? sf::Color::Red : sf::Color::White);
            target.draw(m_items[i]);
        }
    }

    void drawScores(sf::RenderTarget& target)
    {
        sf::Text title(m_font, "Wyniki", 48);
        title.setPosition({
            static_cast<float>(m_windowWidth) / 2.f - 100.f,
            static_cast<float>(m_windowHeight) / 2.f - 60.f
        });
        target.draw(title);

        sf::Text hint(m_font, "Nacisnij Escape, aby wrocic", 24);
        hint.setPosition({
            static_cast<float>(m_windowWidth) / 2.f - 180.f,
            static_cast<float>(m_windowHeight) / 2.f + 20.f
        });
        target.draw(hint);
    }
};
