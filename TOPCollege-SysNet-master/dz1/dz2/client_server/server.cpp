#include "TcpServer.hpp"
#include <iostream>

int main() {
    try {
        TcpServer server(8080);
        std::cout << "Сервер запущен на порту 8080. Ожидание клиента...\n";

        ClientSession client = server.accept();
        std::cout << "Клиент подключился!\n";

        std::string msg = client.receiveString();
        std::cout << "Получено от клиента: " << msg << "\n";

        client.send("Привет от сервера!");
    } catch (const std::exception& e) {
        std::cerr << "Ошибка сервера: " << e.what() << "\n";
    }
    return 0;
}
