#include "Game.h"
#include "Tile.h"

#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init();   
	font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf");
	menu_text1.setString("Press to Connect to a game");
	menu_text2.setString("Press to Host a game");
	menu_text1.setFont(font);
	menu_text2.setFont(font);
	menu_text1.setPosition(sf::Vector2f(850,150));
	menu_text2.setPosition(sf::Vector2f(850,250));
	menu_active = Gamestate::MENU;
	chat.setFont(font);


	menubutton1_texture = new sf::Texture();
	menubutton2_texture = new sf::Texture();


    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
    board->render(); 
	if (menu_active==Gamestate::MENU)
	{
		window.draw(menu_text1);
		window.draw(menu_text2);
	}
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{

    board->mouseButtonPressed(event);
	if (menu_active==Gamestate::MENU)
	{
		if (menu_text1.getGlobalBounds().contains(sf::Vector2f(event->position)))
		{
			std::cout << "Connect button pressed" << std::endl;
			menu_active = Gamestate::GAME;
			client = std::make_unique<Client>();
			client->connect();
			client->run();
			
		}
		else if (menu_text2.getGlobalBounds().contains(sf::Vector2f(event->position)))
		{
			std::cout << "Host button pressed" << std::endl;
			menu_active = Gamestate::GAME;
			server = std::make_unique<Server>();
			server->init();
			server->run();
			
		}
	}

}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	if (event->scancode == sf::Keyboard::Scancode::C)
	{
		menu_active = Gamestate::GAME;
	}
	if (event->scancode == sf::Keyboard::Scancode::H)
	{
		menu_active = Gamestate::GAME;
	}
}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}




