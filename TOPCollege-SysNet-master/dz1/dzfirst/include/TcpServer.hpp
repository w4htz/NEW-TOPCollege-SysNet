#pragma once

#include "TcpSocket.hpp"

class ClientSession : protected TcpSocket {
public:
    explicit ClientSession(TcpSocket&& socket) : TcpSocket(std::move(socket)) {}

    using TcpSocket::send;
    using TcpSocket::receiveString;
    using TcpSocket::receiveBytes;
};

class TcpServer : protected TcpSocket {
public:
    explicit TcpServer(uint16_t port, int backlog = 5) {
        bindAndListen(port, backlog);
    }

    ClientSession accept() const {
        return ClientSession(acceptConnection());
    }
};
