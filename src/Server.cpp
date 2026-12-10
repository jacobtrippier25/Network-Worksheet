#include "Server.h"
#include <iostream>

Server::Server() 
{

}

Server::~Server()
{
  
}

void Server::init() 
{
  if (listener == nullptr) 
  {
	listener = std::make_unique<sf::TcpListener>();
  }

  if (listener->listen(53000) != sf::Socket::Status::Done) 
  {
	std::cout << "Couldn't bind listener to port 53000" << std::endl;
  }
}

void Server::run()
{
  while (running) 
  {
	// add new connections to the connections vector
	sf::TcpSocket& c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());

	// check new connection finishes properly
	if (listener->accept(c_sock) != sf::Socket::Status::Done) 
	{
	  // connection didnt finish properly, remove it from the vector
	  connections.pop_back();
	  std::cout << "Connection failed on server side" << std::endl;
	  continue;
	}

	std::cout << "Client connected: @ " << c_sock.getRemotePort() << std::endl;
  }
}
