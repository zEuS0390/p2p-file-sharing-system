#ifndef P2P_FSS_NETWORK_CLIENT_HPP
#define P2P_FSS_NETWORK_CLIENT_HPP

#include <cstdint>
#include <string>

#include "p2p_fss/network/ConnectionManager.hpp"
#include "p2p_fss/types/MessageType.hpp"

class Client
{
public:
  Client(const std::string& hostname, std::uint16_t port);
  ~Client();
  template <typename Func>
  void onMessageResponse(Func&& handler);
  template <typename Func>
  void onFileDownloadResponse(Func&& handler);
  template <typename Func>
  void onFileChunk(Func&& handler);
  template <typename Func>
  void onFileUploadResponse(Func&& handler);
  template <typename Func>
  void onFileUploadProgress(Func&& handler);
  template <typename Func>
  void onFileEnd(Func&& handler);
  void disconnect();
  void stopLoop();
  void startLoop();
  void sendMessage(const std::string& message);
  void downloadFile(const std::string& filename);
  void uploadFile(const std::string& filename);
  bool isConnected();
private:
  ConnectionManager m_connection_manager;
  std::atomic<bool> m_is_event_running;
  std::atomic<int>  m_socket_fd;
};

template <typename Func>
void Client::onMessageResponse(Func&& handler)
{
  m_connection_manager.on<MessageType::MESSAGE_RESPONSE>(std::forward<Func>(handler));
}

template <typename Func>
void Client::onFileDownloadResponse(Func&& handler)
{
  m_connection_manager.on<MessageType::FILE_DOWNLOAD_RESPONSE>(std::forward<Func>(handler));
}

template <typename Func>
void Client::onFileChunk(Func&& handler)
{
  m_connection_manager.on<MessageType::FILE_CHUNK>(std::forward<Func>(handler));
}

template <typename Func>
void Client::onFileUploadResponse(Func&& handler)
{
  m_connection_manager.on<MessageType::FILE_UPLOAD_RESPONSE>(std::forward<Func>(handler));
}

template <typename Func>
void Client::onFileUploadProgress(Func&& handler)
{
  m_connection_manager.on<MessageType::FILE_UPLOAD_PROGRESS>(std::forward<Func>(handler));
}

template <typename Func>
void Client::onFileEnd(Func&& handler)
{
  m_connection_manager.on<MessageType::FILE_END>(
    std::forward<Func>(handler)
  );
}

#endif // P2P_FSS_NETWORK_CLIENT_HPP

