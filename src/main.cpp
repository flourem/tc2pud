#include <iostream>
#include <print>
#include <boost/asio.hpp>

namespace ip = boost::asio::ip;

int main() {
    try {
        boost::asio::io_context io;
        ip::tcp::resolver resolver(io);

        auto endpoints = resolver.resolve("foo.com", "http");
        for (const auto& entry : endpoints) {
            const auto& ep = entry.endpoint();
            std::println("{} {}",ep.address().to_string(),ep.port());
        }
    } catch (const std::exception& e) {
        std::println("Resolve error: {}", e.what());
        return 1;
    }
}