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

awaitable<void> readTCP(tcp::socket &socket)
{
    std::array<char, 128> buf{};

    while (true) {
        boost::system::error_code ec;
        std::size_t bytes = co_await socket.async_read_some(
            boost::asio::buffer(buf),
            boost::asio::redirect_error(use_awaitable, ec)
        );

        if (ec == boost::asio::error::eof) {
            std::println("\nConnection closed");
            break;
        }
        if (ec) {
            std::println("Error: {}", ec.message());
            break;
        }

        std::cout.write(buf.data(), static_cast<std::streamsize>(bytes));
        std::cout.flush();
    }
}

int main()
{
    try {
        boost::asio::io_context io;
        tcp::socket socket(io);

        co_spawn(io, [&socket]() -> awaitable<void> {
            tcp::endpoint endpoint{boost::asio::ip::make_address("127.0.0.1"), 5000};
            co_await socket.async_connect(endpoint, use_awaitable);
            co_await readTCP(socket);
        }, detached);

        io.run();
    } catch (const std::exception &e) {
        std::println("Fatal: {}", e.what());
        return 1;
    }
}