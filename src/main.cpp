#include <array>
#include <iostream>
#include <print>
#include <span>
#include <boost/asio.hpp>

using boost::asio::awaitable;
using boost::asio::co_spawn;
using boost::asio::detached;
using boost::asio::use_awaitable;
using boost::asio::ip::tcp;
using boost::asio::ip::udp;


awaitable<std::size_t> readTCP(tcp::socket &socket, std::span<char> buf)
{
    boost::system::error_code ec;
    std::size_t bytes = co_await socket.async_read_some(
        boost::asio::buffer(buf.data(), buf.size()),
        boost::asio::redirect_error(use_awaitable, ec)
    );

    if (ec == boost::asio::error::eof) {
        std::println("| CONNECTION CLOSED |");
        co_return 0;
    }
    if (ec) {
        std::println("ERROR: {}", ec.message());
        co_return 0;
    }
    co_return bytes;
}

awaitable<void> sendUDP(
    udp::socket &udp_sock,
    const udp::endpoint &target,
    std::span<const char> payload)
{
    boost::system::error_code ec;
    co_await udp_sock.async_send_to(
        boost::asio::buffer(payload.data(), payload.size()),
        target,
        boost::asio::redirect_error(use_awaitable, ec)
    );

    if (ec) {
        std::println("UDP ERROR: {}", ec.message());
    }
}


awaitable<void> relay(tcp::socket &tcpSOC, udp::socket &udpSOC, const udp::endpoint &udpTarget)
{
    std::array<char, 128> buf{};

    while (true) {
        std::size_t bytes =
                co_await readTCP(tcpSOC, buf);
        if (bytes == 0) break;

        co_await sendUDP(udpSOC, udpTarget, std::span<const char>{buf.data(), bytes});
        std::cout.write(buf.data(), static_cast<std::streamsize>(bytes));
        std::cout.flush();
    }
}


int main()
{
    try {
        boost::asio::io_context io;
        tcp::socket tcpSock(io);
        udp::socket udpSock(io, udp::v4());

        const auto localhost = boost::asio::ip::make_address("127.0.0.1");
        const udp::endpoint udpTarget{localhost, 5001};

        tcpSock.connect({localhost, 5000});

        co_spawn(io, relay(tcpSock, udpSock, udpTarget),
                 [](std::exception_ptr e) {
                     if (e) std::rethrow_exception(e);
                 });

        io.run();
    } catch (const std::exception &e) {
        std::println("Fatal: {}", e.what());
        return 1;
    }
}
