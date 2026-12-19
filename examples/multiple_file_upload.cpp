#include <csignal>
#include <iostream>
#include <string>
#include <thread>
#include <iomanip>

#include "p2p_fss/network/Client.hpp"

struct FileUploadProgress
{
  std::uint64_t file_size {0};
  std::uint64_t bytes_sent {0};
};

// Main Entry Point of the Program
int main(int argc, const char* argv[])
{
  if (argc < 4)
  {
    std::cerr << "Usage: "
              << argv[0]
              << " <hostname> <port> <filename1> <filename2> <filename3> ..."
              << std::endl;
    return 1;
  }

  std::string hostname {argv[1]};
  std::uint16_t port = std::stoi(argv[2]);
  std::string filename {argv[3]};

  static Client client {hostname, port};

  auto handler = [](int){
    client.disconnect();
    client.stopLoop();
  };

  std::signal(SIGTERM, handler);
  std::signal(SIGINT, handler);

  std::unordered_map<std::uint64_t, FileUploadProgress> file_uploads;

  client.onFileUploadResponse([&file_uploads](std::uint64_t transfer_id, std::uint64_t file_size) {
      file_uploads.emplace(transfer_id, FileUploadProgress{file_size, 0});
    }
  );

  client.onFileUploadProgress([&file_uploads](std::uint64_t transfer_id, std::uint64_t bytes_sent, std::uint64_t file_size) {
      auto it {file_uploads.find(transfer_id)};
      if (it == file_uploads.end())
        return;
      file_uploads[transfer_id].bytes_sent = bytes_sent;
      file_uploads[transfer_id].file_size = file_size;
      if (file_uploads[transfer_id].bytes_sent == file_uploads[transfer_id].file_size)
        file_uploads.erase(transfer_id);
    }
  );

  std::thread eventThread {&Client::startLoop, std::ref(client)};

  for (int i {3}; i < argc; ++i)
    client.uploadFile(argv[i]);

  while (client.isConnected())
  {
    std::cout << "\r\033[2K";
    for (const auto& [key, value]: file_uploads)
    {
      std::cout << key
                << ": "
                << ((static_cast<double>(value.bytes_sent) / static_cast<double>(value.file_size)) * 100)
                << "%; ";
    }
    std::cout << std::fixed << std::setprecision(2) << std::flush;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }

  eventThread.join();

  return 0;
}

