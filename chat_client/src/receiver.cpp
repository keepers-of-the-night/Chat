#include "receiver.h"
#include <iostream>

const int BUFFER_SIZE = 4096;

void receiverThread(SOCKET sock, std::atomic<bool>& running)
{
    char buffer[BUFFER_SIZE];
    while(running)
    {
        int bytesReceived = recv(sock, buffer, BUFFER_SIZE - 1, 0);
        if(bytesReceived == SOCKET_ERROR)
        {
            std::cerr << "Ошибка при приёме данных: " << WSAGetLastError() << std::endl;
            break;
        }
        else if(bytesReceived == 0)
        {
            std::cout << "\n[Сервер] Соединение закрыто сервером." << std::endl;
            break;
        }
        buffer[bytesReceived] = '\0';
        std::cout << buffer;
    }
    running = false;
}