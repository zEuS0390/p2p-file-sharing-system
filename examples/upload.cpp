#include <iostream>
#include <cstring>
#include <ostream>
#include <string>
#include <thread>
#include <csignal>
#include <iomanip>

#include "p2p_fss/network/Client.hpp"

// Main Entry Point of the Program
int main(int argc, const char* argv[])
{
  if (argc != 4)
  {
    std::cerr << "Usage: "
              << argv[0]
              << " <hostname> <port> <filename>"
              << std::endl;
    return 1;
  }

  std::string hostname {argv[1]};
  std::uint16_t port = std::stoi(argv[2]);
  std::string filename {argv[3]};

  static Client client {hostname, port};

  auto handler = []([[maybe_unused]] int signal_number) {
    client.disconnect();
    client.stopLoop();
  };

  std::signal(SIGTERM, handler);
  std::signal(SIGINT, handler);

  std::unordered_map<std::uint64_t, std::vector<std::uint64_t> > file_uploads;

  client.onFileUploadResponse([&file_uploads](std::uint64_t transfer_id, [[maybe_unused]] std::uint64_t file_size) {
      file_uploads.emplace(transfer_id, std::vector<std::uint64_t>{0, 0});
    }
  );

  client.onFileUploadProgress([&file_uploads](std::uint64_t transfer_id, std::uint64_t bytes_sent, std::uint64_t file_size) {
      auto it {file_uploads.find(transfer_id)};
      if (it != file_uploads.end())
      {
        std::cout << "\r\033[2K"
                  << bytes_sent
                  << "/"
                  << file_size
                  << " "
                  << ((static_cast<double>(bytes_sent) / static_cast<double>(file_size)) * 100)
                  << "%"
                  << std::fixed
                  << std::setprecision(1)
                  << std::flush;
        if (bytes_sent == file_size)
        {
          std::cout << "\nFile upload complete.\n" << std::flush;
          file_uploads.erase(it);
          client.disconnect();
          client.stopLoop();
        }
      }
    }
  );

  std::thread eventThread {&Client::startLoop, std::ref(client)};

  client.uploadFile(filename);

  eventThread.join();

  return 0;
}

