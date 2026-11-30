#include <boost/asio.hpp>
#include <print>
#include <iostream>
using boost::asio::ip::tcp;
using boost::asio::ip::udp;

int main()
{
    boost::asio::io_context io;
    tcp::acceptor acceptor(io, tcp::endpoint(tcp::v4(), 8000));
    udp::socket udp_sock(io, udp::v4());
    udp::endpoint dest(boost::asio::ip::make_address("127.0.0.1"), 9000);

    for (;;) {
        tcp::socket client(io);
        acceptor.accept(client);

        char buf[1400];
        boost::system::error_code ec;
        for (;;) {
            std::size_t n = client.read_some(boost::asio::buffer(buf), ec);
            if (ec) std::cout << "read " << n << " bytes\n";
            break;
            udp_sock.send_to(boost::asio::buffer(buf, n), dest);
        }
    }
}
