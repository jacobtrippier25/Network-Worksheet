
#include "Game.h"
#include "Tile.h"
#include "Server.h"
#include "Client.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>

Game::Game(sf::RenderWindow& window)
    : game_state(GameState::MENU),
      font(),
      window(window)
{
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init();   

    if (!font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
    {
      std::cout << "Failed to load font\n";
      return false;
    }

    host_button->setString("Host Game");
	host_button->setCharacterSize(200);
	host_button->setScale({ 0.4f, 0.4f });
	host_button->setFillColor(sf::Color::White);
    host_button->setPosition(sf::Vector2f(window.getSize().x * 0.8f - host_button->getGlobalBounds().size.x / 2.0f,
        window.getSize().y / 2.5f - host_button->getGlobalBounds().size.y / 2.0f));

    join_button->setString("Join Game");
    join_button->setCharacterSize(200);
    join_button->setScale({ 0.4f, 0.4f });
    join_button->setFillColor(sf::Color::White);
    join_button->setPosition(sf::Vector2f(window.getSize().x * 0.8f - join_button->getGlobalBounds().size.x / 2.0f,
        window.getSize().y / 1.5f - join_button->getGlobalBounds().size.y / 2.0f));

    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
    board->render();
    window.draw(*host_button);
    window.draw(*join_button);
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    board->mouseButtonPressed(event);

    if (game_state == GameState::MENU)
    {
        if (host_button->getGlobalBounds().contains(sf::Vector2f(event->position))) 
        {
            game_state = GameState::GAME;
            std::cout << "Creating server...\n";
            server = std::make_unique<Server>();
            server->init();
            server->run();
        }
        else if (join_button->getGlobalBounds().contains(sf::Vector2f(event->position))) 
        {
            game_state = GameState::GAME;
            std::cout << "Attempting to connect to server...\n";
            client = std::make_unique<Client>();
            client->connect();
        }
    }
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}




