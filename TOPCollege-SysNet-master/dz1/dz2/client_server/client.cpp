#include "TcpClient.hpp"
#include <iostream>

int main() {
    try {
        TcpClient client("127.0.0.1", 8080);
        client.send("Привет, сервер!");

        std::string reply = client.receiveString();
        std::cout << "Ответ сервера: " << reply << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Ошибка клиента: " << e.what() << "\n";
    }
    return 0;
}
