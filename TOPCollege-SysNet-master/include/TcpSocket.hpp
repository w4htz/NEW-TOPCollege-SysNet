#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <stdexcept>

class TcpSocket {
public:
    TcpSocket();
    virtual ~TcpSocket();


    TcpSocket(const TcpSocket&) = delete;
    TcpSocket& operator=(const TcpSocket&) = delete;

    TcpSocket(TcpSocket&& other) noexcept;
    TcpSocket& operator=(TcpSocket&& other) noexcept;

    void send(const std::string& data) const;
    void send(const std::vector<uint8_t>& data) const;

    std::string receiveString(size_t maxBytes = 1024) const;
    std::vector<uint8_t> receiveBytes(size_t maxBytes = 1024) const;

protected:
    explicit TcpSocket(intptr_t rawDescriptor);

    void bindAndListen(uint16_t port, int backlog = 5);
    TcpSocket acceptConnection() const;
    void connectTo(const std::string& ip, uint16_t port);

private:mkdir build && cd build
cmake ..
cmake --build .

    intptr_t sockFd_;

    static void initNetwork();
    static void cleanupNetwork();
};
