#include "protocol.h"

int main() {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed\n";
        return 1;
    }
#endif

    socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCK) {
        std::cerr << "Error creating socket\n";
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    if (connect(sock, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) < 0) {
        std::cerr << "Connection failed\n";
        CLOSE_SOCKET(sock);
        return 1;
    }

    SupportTicket ticket;
    std::cout << "=== Новая заявка в техподдержку ===\n";
    std::cout << "Имя заявителя: ";
    std::getline(std::cin, ticket.applicantName);

    std::cout << "Описание проблемы: ";
    std::getline(std::cin, ticket.problemDescription);

    std::cout << "Приоритет (целое число, например 1-5): ";
    std::cin >> ticket.priority;

    std::cout << "Время решения (в часах, вещественное число): ";
    std::cin >> ticket.resolutionTime;

    // Сериализация данных
    std::vector<char> data = serialize(ticket);
    uint32_t dataSize = static_cast<uint32_t>(data.size());

    // Отправка размера пакета и самих данных
    send(sock, reinterpret_cast<const char*>(&dataSize), sizeof(dataSize), 0);
    send(sock, data.data(), dataSize, 0);

    std::cout << "Заявка успешно отправлена на сервер!\n";

    CLOSE_SOCKET(sock);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
