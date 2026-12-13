#include <SFML/Graphics.hpp>

#include "Game.h"
#include "Menu.h"

enum class GameState
{
    Menu,
    Playing,
    Scores,
    Exiting
};

int main()
{
    const unsigned int szerokosc = 1200;
    const unsigned int wysokosc = 900;
    sf::RenderWindow window(sf::VideoMode({szerokosc, wysokosc}), "Menu");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    GameState currentState = GameState::Menu;

    while (window.isOpen() && currentState != GameState::Exiting)
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                currentState = GameState::Exiting;
                window.close();
            }
            else if (const auto *key = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == GameState::Menu)
                {
                    if (key->code == sf::Keyboard::Key::Up)
                        menu.moveUp();
                    else if (key->code == sf::Keyboard::Key::Down)
                        menu.moveDown();
                    else if (key->code == sf::Keyboard::Key::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            game.start();
                            currentState = GameState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1)
                            currentState = GameState::Scores;
                        else
                            currentState = GameState::Exiting;
                    }
                }
                else if (key->code == sf::Keyboard::Key::Escape)
                {
                    currentState = GameState::Menu;
                }
            }
        }

        if (!window.isOpen())
            break;

        if (currentState == GameState::Playing)
            game.update();

        window.clear();
        if (currentState == GameState::Menu)
            menu.draw(window);
        else if (currentState == GameState::Playing)
            game.render(window);
        else if (currentState == GameState::Scores)
            menu.drawScores(window);
        else
            window.close();
        window.display();
    }

    return 0;
}