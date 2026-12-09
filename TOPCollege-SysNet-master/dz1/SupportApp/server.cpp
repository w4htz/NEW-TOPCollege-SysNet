#include "protocol.h"
#include <fstream>
#include <sstream>

int main() {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Ошибка инициализации WSAStartup\n";
        return 1;
    }
#endif

    socket_t serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock == INVALID_SOCK) {
        std::cerr << "Ошибка создания сокета\n";
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);

    if (bind(serverSock, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) < 0) {
        std::cerr << "Ошибка привязки порта (bind)\n";
        CLOSE_SOCKET(serverSock);
        return 1;
    }

    listen(serverSock, 5);
    std::cout << "Сервер запущен и ожидает подключения на порту 8080...\n";

    while (true) {
        sockaddr_in clientAddr{};
        socklen_t clientLen = sizeof(clientAddr);
        socket_t clientSock = accept(serverSock, reinterpret_cast<sockaddr*>(&clientAddr), &clientLen);

        if (clientSock == INVALID_SOCK) {
            std::cerr << "Ошибка подключения клиента (accept)\n";
            continue;
        }

        // Получаем размер входящего пакета
        uint32_t dataSize = 0;
        int bytesReceived = recv(clientSock, reinterpret_cast<char*>(&dataSize), sizeof(dataSize), 0);

        if (bytesReceived > 0 && dataSize > 0) {
            std::vector<char> buffer(dataSize);
            size_t totalReceived = 0;

            // Считываем все данные до конца
            while (totalReceived < dataSize) {
                int r = recv(clientSock, buffer.data() + totalReceived, dataSize - totalReceived, 0);
                if (r <= 0) break;
                totalReceived += r;
            }

            if (totalReceived == dataSize) {
                // Десериализация
                SupportTicket ticket = deserialize(buffer);

                std::ostringstream output;
                output << "----------------------------------------\n"
                       << "Новая заявка в техподдержку:\n"
                       << "  Заявитель:      " << ticket.applicantName << "\n"
                       << "  Проблема:       " << ticket.problemDescription << "\n"
                       << "  Приоритет:      " << ticket.priority << "\n"
                       << "  Время решения:  " << ticket.resolutionTime << " ч.\n"
                       << "----------------------------------------\n";

                // 1. Вывод в консоль
                std::cout << output.str();

                // 2. Вывод в файл (дополнительное задание)
                std::ofstream outFile("tickets.txt", std::ios::app);
                if (outFile.is_open()) {
                    outFile << output.str();
                    outFile.close();
                } else {
                    std::cerr << "Не удалось открыть файл tickets.txt для записи!\n";
                }
            }
        }

        CLOSE_SOCKET(clientSock);
    }

    CLOSE_SOCKET(serverSock);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
