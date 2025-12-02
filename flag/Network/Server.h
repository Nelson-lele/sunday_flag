#pragma once

#ifdef _WIN32
#define _WIN32_WINNT 0x0A000
#endif

#include <asio.hpp>
#include <asio/ts/buffer.hpp>
#include <asio/ts/internet.hpp>


class Server
{
private:
	asio::error_code m_ec;
	asio::io_context m_Context;
public:
	void ConnectClient();

};

