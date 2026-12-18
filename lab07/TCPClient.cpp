#include "tcp_lines.h"

int run(SOCKET client)
{
    sockaddr_in address = loopback();
    if (connect(client, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
    {
        return socket_error("connect");
    }
    std::cout << "Connected to 127.0.0.1:" << port << " (/quit to stop)\n";

    std::string message;
    std::string echo;
    while (read_message(message))
    {
        if (!send_line(client, message))
        {
            return 1;
        }
        int result = receive_line(client, echo);
        if (result == 0)
            std::cerr << "Server closed before replying.\n";
        if (result != 1)
            return 1;
        std::cout << "SERVER> " << echo << '\n';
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

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);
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
