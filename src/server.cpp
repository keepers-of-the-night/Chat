#include "server.h"
#include "networking.h"
#include "client_handler.h"
#include "client_manager.h"
#include <iostream>
#include <thread>

void runServer(int port)
{
    if(!initializeWinsock())
        return;

    SOCKET listenSocket = createServerSocket(port);
    if(listenSocket == INVALID_SOCKET)
    {
        cleanupWinsock();
        return;
    }

    std::cout << "Чат-сервер запущен на порту " << port << ". Ожидание подключений..." << std::endl;

    ClientManager manager;

    while(true)
    {
        sockaddr_in clientAddr;
        int clientAddrSize = sizeof(clientAddr);
        SOCKET clientSocket = accept(listenSocket, reinterpret_cast<sockaddr*>(&clientAddr), &clientAddrSize);
        if(clientSocket == INVALID_SOCKET)
        {
            std::cerr << "Ошибка accept: " << WSAGetLastError() << std::endl;
            break;
        }
        std::thread clientThread(clientHandler, clientSocket, clientAddr, std::ref(manager));
        clientThread.detach();
    }

    closesocket(listenSocket);
    cleanupWinsock();
    std::cout << "Сервер завершил работу." << std::endl;
}