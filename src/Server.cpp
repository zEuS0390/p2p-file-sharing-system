#include <cstdint>

#include "p2p_fss/network/Server.hpp"

Server::Server(std::uint16_t port):
  m_is_event_running{false}
{
  m_connection_manager.initListeners(port);
  m_connection_manager.startListening();
}

void Server::startLoop()
{
  m_is_event_running.store(true);
  while (m_is_event_running.load())
    m_connection_manager.handleEvents();
}

void Server::stopLoop()
{
  m_is_event_running.store(false);
}

Server::~Server()
{
  stopLoop();
  m_connection_manager.stopListening();
}
