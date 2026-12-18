#pragma once

#include <WS2tcpip.h>
#include <iostream>
#include <string>

constexpr int port = 54000;
constexpr int max_message = 1024;

inline sockaddr_in loopback()
{
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    return address;
}

inline int socket_error(const char* operation)
{
    std::cerr << operation << ": " << WSAGetLastError() << '\n';
    return 1;
}

// Оба клиента читают целую строку, включая пробелы.
inline bool read_message(std::string& message)
{
    while (true)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, message))
            return false;
        if (message.size() <= max_message)
            return true;
        std::cerr << "Maximum message length: " << max_message << " bytes.\n";
    }
}
