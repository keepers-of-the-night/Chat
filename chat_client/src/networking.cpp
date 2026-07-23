#include "networking.h"
#include <iostream>
#include <ws2tcpip.h>

bool initializeWinsock()
{
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2,2), &wsaData);
    if(result != 0)
    {
        std::cerr << "Ошибка WSAStartup: " << result << std::endl;
        return false;
    }
    return true;
}

SOCKET connectToServer(const std::string& ip, int port)
{
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sock == INVALID_SOCKET)
    {
        std::cerr << "Ошибка socket: " << WSAGetLastError() << std::endl;
        return INVALID_SOCKET;
    }
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    if(inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr) <= 0)
    {
        std::cerr << "Неверный IP-адрес: " << ip << std::endl;
        closesocket(sock);
        return INVALID_SOCKET;
    }
    if(connect(sock, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) == SOCKET_ERROR)
    {
        std::cerr << "Ошибка connect: " << WSAGetLastError() << std::endl;
        closesocket(sock);
        return INVALID_SOCKET;
    }
    return sock;
}

void cleanupWinsock()
{
    WSACleanup();
}