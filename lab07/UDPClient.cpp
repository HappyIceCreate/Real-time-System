#include "net.h"
#include <string>

int run(SOCKET client)
{
    sockaddr_in address = loopback();
    std::cout << "UDP server 127.0.0.1:" << port << " (/quit to stop)\n";

    std::string message;
    while (read_message(message))
    {
        if (sendto(client, message.data(), static_cast<int>(message.size()), 0,
            (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
        {
            return socket_error("sendto");
        }
        std::cout << "Sent: " << message << '\n';
        if (message == "/quit")
        {
            break;
        }
    }
    return 0;
}

int main()
{
    WSADATA data{};
    int error = WSAStartup(MAKEWORD(2, 2), &data);
    if (error != 0)
    {
        std::cerr << "WSAStartup: " << error << '\n';
        return 1;
    }

    SOCKET client = socket(AF_INET, SOCK_DGRAM, 0);
    if (client == INVALID_SOCKET)
    {
        socket_error("socket");
        WSACleanup();
        return 1;
    }

    int result = run(client);
    closesocket(client);
    WSACleanup();
    return result;
}
