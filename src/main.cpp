#include <print>
#include <array>
#include<iostream>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

void readTCP(tcp::socket &socket)
{
    std::array<char, 128> buf;
    boost::system::error_code ec;

    std::size_t bytes{boost::asio::read(socket, boost::asio::buffer(buf), ec)};

    if (ec == boost::asio::error::eof) {
        std::println("Connection closed");
    } else if (ec) {
        std::println("Error: {}", ec.message());
    } else {
        std::cout.write(buf.data(), bytes);
    }
}

int main()
{
    try {
        boost::asio::io_context io;
        tcp::socket socket(io);

        tcp::resolver resolver(io);
        auto endpoints = resolver.resolve("127.0.0.1", "5000");
        boost::asio::connect(socket, endpoints);

        readTCP(socket);
    } catch (const std::exception &e) {
        std::println("Fatal: {}", e.what());
        return 1;
    }
}

