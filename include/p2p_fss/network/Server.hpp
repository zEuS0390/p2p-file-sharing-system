#ifndef P2P_FSS_NETWORK_SERVER_HPP
#define P2P_FSS_NETWORK_SERVER_HPP

#include <cstdint>
#include <utility>

#include "p2p_fss/network/ConnectionManager.hpp"

class Server 
{
public:
  Server(std::uint16_t port);
  ~Server();
  void startLoop();
  void stopLoop();
  template <typename Func>
  void onMessageRequest(Func&& func);
private:
  ConnectionManager m_connection_manager;
  std::atomic<bool> m_is_event_running;
};

template <typename Func>
void Server::onMessageRequest(Func&& handler)
{
  m_connection_manager.on<MessageType::MESSAGE_REQUEST>(
    std::forward<Func>(handler)
  );
}

#endif // P2P_FSS_NETWORK_SERVER_HPP
