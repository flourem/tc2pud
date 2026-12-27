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
        std::println("UDP send error: {}", ec.message());
    }
}


int main() { return 0; }
