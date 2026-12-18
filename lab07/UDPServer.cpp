#include "net.h"
#include <string>

int run(SOCKET server)
{
    sockaddr_in address = loopback();
    if (bind(server, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
    {
        return socket_error("bind");
    }

    std::cout << "UDP 127.0.0.1:" << port << ", waiting for datagrams" << std::endl;
    while (true)
    {
        sockaddr_in client{};
        int client_length = sizeof(client);
        char buffer[max_message]{};
        const int bytes = recvfrom(server, buffer, sizeof(buffer), 0,
            (sockaddr*)&client, &client_length);
        if (bytes == SOCKET_ERROR)
        {
            return socket_error("recvfrom");
        }
        char ip[INET_ADDRSTRLEN]{};
        inet_ntop(AF_INET, &client.sin_addr, ip, sizeof(ip));
        const std::string message(buffer, bytes);
        std::cout << ip << ':' << ntohs(client.sin_port) << " > " << message << std::endl;
        if (message == "/quit")
        {
            break;
        }
    }
    std::cout << "UDP server stopped.\n";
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

    SOCKET server = socket(AF_INET, SOCK_DGRAM, 0);
    if (server == INVALID_SOCKET)
    {
        socket_error("socket");
        WSACleanup();
        return 1;
    }

    int result = run(server);
    closesocket(server);
    WSACleanup();
    return result;
}
