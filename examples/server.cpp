#include <csignal>
#include <string_view>

#include "p2p_fss/network/Server.hpp"

// Main Entry Point of the Program
int main(int argc, const char** argv)
{
  if (argc != 2)
  {
    std::cerr << "Usage: "
              << argv[0]
              << " <port>"
              << std::endl;
    return 1;
  }
  std::uint16_t port = std::stoi(argv[1]);

  static Server server {port};

  auto handler = [](int){ server.stopLoop(); };

  std::signal(SIGTERM, handler);
  std::signal(SIGINT, handler);

  server.onMessageRequest([]([[maybe_unused]] std::uint64_t request_id, std::string_view str_view) {
    std::cout << str_view << std::endl;
  });

  server.startLoop();
}
