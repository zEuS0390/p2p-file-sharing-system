#ifndef P2P_FSS_NETWORK_CONNECTION_MANAGER_HPP
#define P2P_FSS_NETWORK_CONNECTION_MANAGER_HPP

#include <unordered_map>
#include <unordered_set>
#include <sys/epoll.h>
#include <memory>
#include <atomic>
#include <string>
#include <mutex>
#include <queue>

#include "p2p_fss/network/MessageHandler.hpp"
#include "p2p_fss/IOMultiplexer.hpp"
#include "p2p_fss/types/MessageType.hpp"
#include "p2p_fss/types/Connection.hpp"
#include "p2p_fss/types/Command.hpp"

class ConnectionManager
{
private:
  using Commands = std::queue<Command::Type>;
  using Connections = std::unordered_map<int, std::unique_ptr<Connection> >;
  void processCommand(Command::AddAllListenerSockets& command);
  void processCommand(Command::AddConnection& command);
  void processCommand(Command::RemoveConnection& command);
  void processCommand(Command::SendMessage& command);
  void processCommands();
  void parseIncomingMessage(Connection& connection);
public:
  ConnectionManager();
  ~ConnectionManager();
  void initListeners(std::uint16_t port);
  void startListening();
  void stopListening();
  void handleEvents();
  void dispatchEvent(int fd, epoll_event& ev);
  int connect(const std::string& hostname, std::uint16_t port);
  int disconnect(int fd);
  int send(int fd, const MessageType& message_type, const char* data, std::size_t length);
  template <MessageType T, typename Func>
  void on(Func&& func);
protected:
  MessageHandler            m_message_handler;
  IOMultiplexer             m_io_multiplexer;
  std::mutex                m_mutex;
  std::atomic<bool>         m_is_listen_running;
  std::atomic<int>          m_command_fd;
  std::unordered_set<int>   m_listen_fds;
  Commands                  m_commands;
  Connections               m_connections;
};

template <MessageType T, typename Func>
void ConnectionManager::on(Func&& handler)
{
  m_message_handler.on<T>(
    std::forward<Func>(handler)
  );
}

#endif // P2P_FSS_NETWORK_CONNECTION_MANAGER_HPP

