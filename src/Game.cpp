
#include "Game.h"
#include "Tile.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>

Game::Game(sf::RenderWindow& window)
    : game_state(GameState::MENU),
      font(),
      host_button(font),
      join_button(font),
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

    host_button.setString("Host Game");
	host_button.setCharacterSize(200);
	host_button.setScale({0.1f, 0.1f});
	host_button.setFillColor(sf::Color::White);

    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
    board->render();    
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    board->mouseButtonPressed(event);

    if (game_state == GameState::MENU)
    {
        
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




