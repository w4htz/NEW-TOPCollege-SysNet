#include "TcpSocket.hpp"
#include <utility>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    using SocketType = SOCKET;
    constexpr intptr_t INVALID_DESC = static_cast<intptr_t>(INVALID_SOCKET);
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    using SocketType = int;
    constexpr intptr_t INVALID_DESC = -1;
#endif

void TcpSocket::initNetwork() {
#ifdef _WIN32
    static bool initialized = false;
    if (!initialized) {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            throw std::runtime_error("WSAStartup failed");
        }
        initialized = true;
    }
#endif
}

void TcpSocket::cleanupNetwork() {
}

TcpSocket::TcpSocket() : sockFd_(INVALID_DESC) {
    initNetwork();
    SocketType s = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == static_cast<SocketType>(INVALID_DESC)) {
        throw std::runtime_error("Failed to create socket");
    }
    sockFd_ = static_cast<intptr_t>(s);
}

TcpSocket::TcpSocket(intptr_t rawDescriptor) : sockFd_(rawDescriptor) {
    if (sockFd_ == INVALID_DESC) {
        throw std::runtime_error("Invalid socket descriptor");
    }
}

TcpSocket::~TcpSocket() {
    if (sockFd_ != INVALID_DESC) {
#ifdef _WIN32
        ::closesocket(static_cast<SocketType>(sockFd_));
#else
        ::close(static_cast<SocketType>(sockFd_));
#endif
        sockFd_ = INVALID_DESC;
    }
}

TcpSocket::TcpSocket(TcpSocket&& other) noexcept : sockFd_(other.sockFd_) {
    other.sockFd_ = INVALID_DESC;
}

TcpSocket& TcpSocket::operator=(TcpSocket&& other) noexcept {
    if (this != &other) {
        if (sockFd_ != INVALID_DESC) {
#ifdef _WIN32
            ::closesocket(static_cast<SocketType>(sockFd_));
#else
            ::close(static_cast<SocketType>(sockFd_));
#endif
        }
        sockFd_ = other.sockFd_;
        other.sockFd_ = INVALID_DESC;
    }
    return *this;
}

void TcpSocket::bindAndListen(uint16_t port, int backlog) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (::bind(static_cast<SocketType>(sockFd_), reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        throw std::runtime_error("Bind failed");
    }
    if (::listen(static_cast<SocketType>(sockFd_), backlog) < 0) {
        throw std::runtime_error("Listen failed");
    }
}

TcpSocket TcpSocket::acceptConnection() const {
    sockaddr_in clientAddr{};
#ifdef _WIN32
    int addrLen = sizeof(clientAddr);
#else
    socklen_t addrLen = sizeof(clientAddr);
#endif
    SocketType clientSock = ::accept(static_cast<SocketType>(sockFd_), reinterpret_cast<sockaddr*>(&clientAddr), &addrLen);
    if (clientSock == static_cast<SocketType>(INVALID_DESC)) {
        throw std::runtime_error("Accept failed");
    }
    return TcpSocket(static_cast<intptr_t>(clientSock));
}

void TcpSocket::connectTo(const std::string& ip, uint16_t port) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (::inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) <= 0) {
        throw std::runtime_error("Invalid IP address");
    }
    if (::connect(static_cast<SocketType>(sockFd_), reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        throw std::runtime_error("Connection failed");
    }
}

void TcpSocket::send(const std::string& data) const {
    if (::send(static_cast<SocketType>(sockFd_), data.data(), static_cast<int>(data.size()), 0) < 0) {
        throw std::runtime_error("Send failed");
    }
}

void TcpSocket::send(const std::vector<uint8_t>& data) const {
    if (::send(static_cast<SocketType>(sockFd_), reinterpret_cast<const char*>(data.data()), static_cast<int>(data.size()), 0) < 0) {
        throw std::runtime_error("Send failed");
    }
}

std::string TcpSocket::receiveString(size_t maxBytes) const {
    std::string buffer(maxBytes, '\0');
    int bytesRead = ::recv(static_cast<SocketType>(sockFd_), buffer.data(), static_cast<int>(maxBytes), 0);
    if (bytesRead < 0) {
        throw std::runtime_error("Receive failed");
    }
    buffer.resize(static_cast<size_t>(bytesRead));
    return buffer;
}

std::vector<uint8_t> TcpSocket::receiveBytes(size_t maxBytes) const {
    std::vector<uint8_t> buffer(maxBytes);
    int bytesRead = ::recv(static_cast<SocketType>(sockFd_), reinterpret_cast<char*>(buffer.data()), static_cast<int>(maxBytes), 0);
    if (bytesRead < 0) {
        throw std::runtime_error("Receive failed");
    }
    buffer.resize(static_cast<size_t>(bytesRead));
    return buffer;
}
