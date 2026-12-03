#pragma once
#include <SFML/Network.hpp>
#include <iostream>
#include <atomic>
#include <thread>
#include <ctime>
class Client
{
public:
	void connect();
	void input();
	void run();
	std::atomic<bool> running = false;
	std::atomic<bool> connected = false;
	std::string uip;

private:
	std::unique_ptr<sf::TcpSocket> socket;
};