#include "networking.h"
#include <iostream>
#include <ws2tcpip.h>   // для inet_ntop (если используется)

bool initializeWinsock()
{
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if(result != 0)
    {
        std::cerr << "Ошибка WSAStartup: " << result << std::endl;
        return false;
    }
    return true;
}

SOCKET createServerSocket(int port)
{
    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(listenSocket == INVALID_SOCKET)
    {
        std::cerr << "Ошибка socket: " << WSAGetLastError() << std::endl;
        return INVALID_SOCKET;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if(bind(listenSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) == SOCKET_ERROR)
    {
        std::cerr << "Ошибка bind: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        return INVALID_SOCKET;
    }

    if(listen(listenSocket, 5) == SOCKET_ERROR)
    {
        std::cerr << "Ошибка listen: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        return INVALID_SOCKET;
    }

    return listenSocket;
}

void cleanupWinsock()
{
    WSACleanup();
}