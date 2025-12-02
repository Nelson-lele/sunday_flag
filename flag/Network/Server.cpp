#include "Server.h"

#include <print>

void Server::ConnectClient()
{
	asio::ip::tcp::endpoint endpoint(asio::ip::make_address("127.0.0.1", m_ec), 8888);
	asio::ip::tcp::socket socket(m_Context);

	socket.connect(endpoint,m_ec);

	if (m_ec)
		std::println("{}", m_ec.message());
}
