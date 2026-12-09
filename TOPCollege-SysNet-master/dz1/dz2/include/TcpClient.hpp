#pragma once

#include "TcpSocket.hpp"

class TcpClient : protected TcpSocket {
public:
    TcpClient(const std::string& ip, uint16_t port) {
        connectTo(ip, port);
    }

    using TcpSocket::send;
    using TcpSocket::receiveString;
    using TcpSocket::receiveBytes;
};