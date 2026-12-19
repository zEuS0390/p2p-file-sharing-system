#include <string_view>
#include <iostream>
#include <string>
#include <thread>
#include <csignal>

#include "p2p_fss/network/Client.hpp"

// Main Entry Point of the Program
int main(int argc, const char** argv)
{
  if (argc != 4)
  {
    std::cerr << "Usage: " << argv[0] << " <hostname> <port> <message>" << std::endl;
    return 1;
  }

  std::string hostname {argv[1]};
  std::uint16_t port = std::stoi(argv[2]);
  std::string message {argv[3]};

  static Client client {hostname, port};

  auto handler = []([[maybe_unused]] int signal_number) {
    client.disconnect();
    client.stopLoop();
  };

  std::signal(SIGTERM, handler);
  std::signal(SIGINT, handler);

  client.onMessageResponse([]([[maybe_unused]] std::uint64_t request_id, std::string_view str_view) {
      std::cout << str_view << std::endl;
      client.disconnect();
      client.stopLoop();
    }
  );

  std::thread eventThread {&Client::startLoop, std::ref(client)};

  client.sendMessage(message);

  eventThread.join();
}

