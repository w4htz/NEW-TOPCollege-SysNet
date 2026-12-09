cmake_minimum_required(VERSION 3.15)
project(SysNet_HW1 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Создаем статическую библиотеку из базового класса
add_library(net_lib STATIC src/TcpSocket.cpp)
target_include_directories(net_lib PUBLIC include)

if(WIN32)
    target_link_libraries(net_lib PRIVATE ws2_32)
endif()

# Исполняемые файлы сервера и клиента
add_executable(server client_server/server.cpp)
target_link_libraries(server PRIVATE net_lib)

add_executable(client client_server/client.cpp)
target_link_libraries(client PRIVATE net_lib)
