#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <cstdint>

// Кроссплатформенная настройка сокетов
#ifdef _WIN32
    #define _WINSOCK_DEPRECATED_NO_WARNINGS
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    using socket_t = SOCKET;
    #define INVALID_SOCK INVALID_SOCKET
    #define CLOSE_SOCKET(s) closesocket(s)
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    using socket_t = int;
    #define INVALID_SOCK -1
    #define CLOSE_SOCKET(s) close(s)
#endif

// Структура заявки в техподдержку
struct SupportTicket {
    std::string applicantName;
    std::string problemDescription;
    int priority;
    double resolutionTime; // в часах
};

// Сериализация структуры в массив байтов
inline std::vector<char> serialize(const SupportTicket& ticket) {
    std::vector<char> buffer;

    auto appendString = [&buffer](const std::string& str) {
        uint32_t len = static_cast<uint32_t>(str.size());
        const char* lenPtr = reinterpret_cast<const char*>(&len);
        buffer.insert(buffer.end(), lenPtr, lenPtr + sizeof(len));
        buffer.insert(buffer.end(), str.begin(), str.end());
    };

    appendString(ticket.applicantName);
    appendString(ticket.problemDescription);

    const char* prioPtr = reinterpret_cast<const char*>(&ticket.priority);
    buffer.insert(buffer.end(), prioPtr, prioPtr + sizeof(ticket.priority));

    const char* timePtr = reinterpret_cast<const char*>(&ticket.resolutionTime);
    buffer.insert(buffer.end(), timePtr, timePtr + sizeof(ticket.resolutionTime));

    return buffer;
}

// Десериализация массива байтов обратно в структуру
inline SupportTicket deserialize(const std::vector<char>& buffer) {
    SupportTicket ticket;
    size_t offset = 0;

    auto readString = [&buffer, &offset]() -> std::string {
        uint32_t len = 0;
        std::memcpy(&len, buffer.data() + offset, sizeof(len));
        offset += sizeof(len);
        std::string str(buffer.data() + offset, len);
        offset += len;
        return str;
    };

    ticket.applicantName = readString();
    ticket.problemDescription = readString();

    std::memcpy(&ticket.priority, buffer.data() + offset, sizeof(ticket.priority));
    offset += sizeof(ticket.priority);

    std::memcpy(&ticket.resolutionTime, buffer.data() + offset, sizeof(ticket.resolutionTime));
    offset += sizeof(ticket.resolutionTime);

    return ticket;
}
