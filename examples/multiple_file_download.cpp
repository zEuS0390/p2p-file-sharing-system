#include <unordered_map>
#include <string_view>
#include <iostream>
#include <iomanip>
#include <string>
#include <thread>
#include <csignal>
#include <mutex>
#include <cstdint>
#include <chrono>

#include "p2p_fss/network/Client.hpp"

struct FileDownloadProgress
{
    std::uint64_t file_size {0};
    std::uint64_t bytes_received {0};
};

// Main Entry Point of the Program
int main(int argc, const char** argv)
{
    if (argc < 4)
    {
        std::cerr << "Usage: " << argv[0]
                  << " <hostname> <port> <filename1> <filename2> ..."
                  << std::endl;
        return 1;
    }

    std::string hostname {argv[1]};
    std::uint16_t port = std::stoi(argv[2]);

    static Client client {hostname, port};

    auto handler = []([[maybe_unused]] int signal_number) {
        client.disconnect();
        client.stopLoop();
    };

    std::signal(SIGTERM, handler);
    std::signal(SIGINT, handler);

    client.onMessageResponse(
        []([[maybe_unused]] std::uint64_t request_id,
           std::string_view str_view)
        {
            std::cout << str_view << std::endl;
        }
    );

    std::unordered_map<std::uint64_t, FileDownloadProgress>
        file_download_progress;

    std::mutex progress_mutex;

    client.onFileDownloadResponse(
        [&file_download_progress, &progress_mutex](
            std::uint64_t transfer_id,
            std::uint64_t file_size)
        {
            std::lock_guard<std::mutex> lock(progress_mutex);

            file_download_progress.emplace(
                transfer_id,
                FileDownloadProgress{file_size, 0}
            );
        }
    );

    client.onFileChunk(
        [&file_download_progress, &progress_mutex](
            std::uint64_t transfer_id,
            std::uint64_t chunk_size)
        {
            std::lock_guard<std::mutex> lock(progress_mutex);

            auto it = file_download_progress.find(transfer_id);

            if (it == file_download_progress.end())
                return;

            it->second.bytes_received += chunk_size;
        }
    );

    client.onFileEnd(
        [&file_download_progress, &progress_mutex](
            std::uint64_t transfer_id)
        {
            std::lock_guard<std::mutex> lock(progress_mutex);

            auto it = file_download_progress.find(transfer_id);

            if (it == file_download_progress.end())
                return;

            file_download_progress.erase(it);
        }
    );

    std::thread eventThread {
        &Client::startLoop,
        std::ref(client)
    };

    for (int i {3}; i < argc; ++i)
        client.downloadFile(argv[i]);

    while (client.isConnected())
    {
        {
            std::lock_guard<std::mutex> lock(progress_mutex);

            std::cout << "\r\033[2K";

            for (const auto& [key, value] : file_download_progress)
            {
                double percentage = 0.0;

                if (value.file_size > 0)
                {
                    percentage =
                        (static_cast<double>(value.bytes_received) /
                         static_cast<double>(value.file_size)) * 100.0;
                }

                std::cout << key << ": "
                          << std::fixed << std::setprecision(2)
                          << percentage << "%; ";
            }

            std::cout << std::flush;
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(100)
        );
    }

    if (eventThread.joinable())
        eventThread.join();

    return 0;
}

