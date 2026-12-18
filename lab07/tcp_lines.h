#pragma once

#include "net.h"

inline bool send_line(SOCKET connection, const std::string& line)
{
    std::string data = line + '\n';
    int size = static_cast<int>(data.size());
    int sent = 0;
    // send может отправить только часть строки.
    while (sent < size)
    {
        int count = send(connection, data.c_str() + sent, size - sent, 0);
        if (count <= 0)
        {
            socket_error("send");
            return false;
        }
        sent += count;
    }
    return true;
}

// 1 — строка получена, 0 — соединение закрыто, -1 — ошибка.
inline int receive_line(SOCKET connection, std::string& line)
{
    line.clear();
    while (true)
    {
        char ch;
        int count = recv(connection, &ch, 1, 0);
        if (count == SOCKET_ERROR)
        {
            socket_error("recv");
            return -1;
        }
        if (count == 0)
        {
            if (line.empty())
                return 0;
            std::cerr << "Incomplete line.\n";
            return -1;
        }
        if (ch == '\n')
            return 1;
        if (line.size() == max_message)
        {
            std::cerr << "Line too long.\n";
            return -1;
        }
        line += ch;
    }
}
