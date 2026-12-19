#include <unordered_map>
#include <string_view>
#include <iostream>
#include <iomanip>
#include <string>
#include <thread>
#include <csignal>

#include "p2p_fss/network/Client.hpp"

// Main Entry Point of the Program
int main(int argc, const char** argv)
{
  if (argc != 4)
  {
    std::cerr << "Usage: " << argv[0] << " <hostname> <port> <filename>" << std::endl;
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

  client.onMessageResponse([]([[maybe_unused]] std::uint64_t request_id, std::string_view str_view) {
      std::cout << str_view << std::endl;
    }
  );

  std::unordered_map<std::uint64_t, std::vector<std::uint64_t> > file_transfer;

  client.onFileDownloadResponse([&file_transfer]( std::uint64_t transfer_id, std::uint64_t file_size) {
      file_transfer.emplace(transfer_id, std::vector<std::uint64_t>{file_size, 0});
    }
  );

  client.onFileChunk([&file_transfer](std::uint64_t transfer_id, std::uint64_t chunk_size) {
      auto it {file_transfer.find(transfer_id)};
      if (it == file_transfer.end())
        return;
      auto& progress {it->second};
      progress.at(1) += chunk_size;
      double bytes_received = progress.at(1);
      double file_size = progress.at(0);
      std::cout << "\r\033[2K"
                << bytes_received
                << "/"
                << file_size
                << " "
                << (bytes_received / file_size) * 100
                << "%"
                << std::fixed
                << std::setprecision(1)
                << std::flush;
    }
  );

  client.onFileEnd([&file_transfer](std::uint64_t transfer_id){
    auto it {file_transfer.find(transfer_id)};
    if (it == file_transfer.end())
      return;
    file_transfer.erase(it);
    std::cout << "\nFile download complete.\n" << std::flush;
    client.disconnect();
    client.stopLoop();
  });

  std::thread eventThread {&Client::startLoop, std::ref(client)};

  client.downloadFile(filename);

  eventThread.join();
}

