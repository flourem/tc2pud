#include <array>
#include <iostream>
#include <print>
#include <string>
#include <boost/asio/experimental/awaitable_operators.hpp>
#include <boost/asio.hpp>

using boost::asio::awaitable;
using boost::asio::co_spawn;
using boost::asio::detached;
using boost::asio::use_awaitable;
using boost::asio::ip::tcp;

void readTCP(tcp::socket &socket)
{
    std::array<char, 128> buf;
    boost::system::error_code ec;

    while (true) {
        std::size_t bytes{socket.read_some(boost::asio::buffer(buf), ec)};

        if (ec == boost::asio::error::eof) {
            std::println("\nConnection closed");
            break;
        } else if (ec) {
            std::println("Error: {}", ec.message());
            break;
        }

        std::cout.write(buf.data(), bytes);
        std::cout.flush();
    }
}

int main()
{
    try {
        boost::asio::io_context io;
        tcp::socket socket(io);
        socket.connect({boost::asio::ip::make_address("127.0.0.1"), 5000});

        readTCP(socket);
    } catch (const std::exception &e) {
        std::println("Fatal: {}", e.what());
        return 1;
    }
}