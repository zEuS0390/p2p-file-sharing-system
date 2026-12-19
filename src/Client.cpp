#include <cstdint>
#include <string>

#include "p2p_fss/network/Client.hpp"
#include "p2p_fss/types/MessageHeaders.hpp"

Client::Client(const std::string& hostname, std::uint16_t port):
  m_is_event_running{false},
  m_socket_fd{-1}
{
  m_socket_fd.store(m_connection_manager.connect(hostname, port));
}

void Client::disconnect()
{
  m_connection_manager.disconnect(m_socket_fd);
}

void Client::startLoop()
{
  m_is_event_running.store(true);
  while (m_is_event_running.load())
    m_connection_manager.handleEvents();
}

void Client::stopLoop()
{
  m_is_event_running.store(false);
}

Client::~Client()
{
  stopLoop();
  m_connection_manager.disconnect(m_socket_fd.load());
}

void Client::sendMessage(const std::string& message)
{
  MessageRequestHeader message_request_header;
  message_request_header.message_size = message.size();

  std::vector<char> payload (sizeof(message_request_header) + message.size());
  std::memcpy(payload.data(), &message_request_header, sizeof(message_request_header));
  std::memcpy(payload.data() + sizeof(message_request_header), message.c_str(), message.size());

  m_connection_manager.send(m_socket_fd, MessageType::MESSAGE_REQUEST, payload.data(), payload.size());
}

void Client::downloadFile(const std::string& filename)
{
  FileDownloadRequestHeader file_download_request_header;
  file_download_request_header.filename_size = filename.size();

  std::vector<char> payload (sizeof(file_download_request_header) + filename.size());
  std::memcpy(payload.data(), &file_download_request_header, sizeof(file_download_request_header));
  std::memcpy(payload.data()+sizeof(file_download_request_header), filename.c_str(), filename.size());

  m_connection_manager.send(m_socket_fd, MessageType::FILE_DOWNLOAD_REQUEST, payload.data(), payload.size());
}

void Client::uploadFile(const std::string& filename)
{
  std::ifstream input_file_stream {filename, std::ios::binary | std::ios::ate};

  if (!input_file_stream.is_open())
  {
    std::cerr << std::strerror(errno) << std::endl;
    input_file_stream.close();
  }

  const std::streamsize file_size {input_file_stream.tellg()};
  input_file_stream.close();

  FileUploadRequestHeader file_upload_request_header;
  file_upload_request_header.filename_size = filename.size();
  file_upload_request_header.file_size = file_size;

  std::vector<char> bytes (filename.size() + sizeof(FileUploadRequestHeader));
  std::memcpy(bytes.data(), &file_upload_request_header, sizeof(FileUploadRequestHeader));
  std::memcpy(bytes.data() + sizeof(FileUploadRequestHeader), filename.data(), filename.size());

  m_connection_manager.send(m_socket_fd, MessageType::FILE_UPLOAD_REQUEST, bytes.data(), bytes.size());
}

bool Client::isConnected()
{
  return m_is_event_running.load();
}
