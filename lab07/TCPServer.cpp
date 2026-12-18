#include "tcp_lines.h"

int run(SOCKET server)
{
    sockaddr_in address = loopback();
    if (bind(server, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
    {
        return socket_error("bind");
    }
    if (listen(server, SOMAXCONN) == SOCKET_ERROR)
    {
        return socket_error("listen");
    }

    std::cout << "TCP 127.0.0.1:" << port << ", waiting for a client" << std::endl;
    sockaddr_in peer{};
    int peer_size = sizeof(peer);
    SOCKET client = accept(server, (sockaddr*)&peer, &peer_size);
    if (client == INVALID_SOCKET)
        return socket_error("accept");
    std::cout << "Client connected from port " << ntohs(peer.sin_port) << std::endl;

    std::string message;
    int result = 0;
    while (true)
    {
        int status = receive_line(client, message);
        if (status == 0)
            break;
        if (status == -1)
        {
            result = 1;
            break;
        }
        std::cout << "Received: " << message << std::endl;
        if (!send_line(client, message))
        {
            result = 1;
            break;
        }
        if (message == "/quit")
            break;
    }
    closesocket(client);
    std::cout << "TCP server stopped.\n";
    return result;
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

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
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
