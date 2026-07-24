#include "server.h"
#include "networking.h"
#include "client_handler.h"
#include "client_manager.h"
#include <iostream>
#include <thread>
#include <atomic>

extern std::atomic<bool> serverRunning;
extern SOCKET g_listenSocket;

static ClientManager manager;

void runServer(int port)
{
    if(!initializeWinsock()) return;

    SOCKET listenSocket = createServerSocket(port);
    if(listenSocket == INVALID_SOCKET)
    {
        cleanupWinsock();
        return;
    }

    g_listenSocket = listenSocket;

    std::cout << "Чат-сервер запущен на порту " << port << "." << std::endl;
    std::cout << "Для остановки нажмите Ctrl+C." << std::endl;

    while(serverRunning)
    {
        sockaddr_in clientAddr;
        int clientAddrSize = sizeof(clientAddr);
        SOCKET clientSocket = accept(listenSocket, reinterpret_cast<sockaddr*>(&clientAddr), &clientAddrSize);
        if(!serverRunning)
            break;
        if(clientSocket == INVALID_SOCKET)
        {
            if(!serverRunning) break;
            std::cerr << "Ошибка accept: " << WSAGetLastError() << std::endl;
            continue;
        }
        std::thread clientThread(clientHandler, clientSocket, clientAddr, std::ref(manager));
        clientThread.detach();
    }

    if(g_listenSocket != INVALID_SOCKET)
    {
        closesocket(g_listenSocket);
        g_listenSocket = INVALID_SOCKET;
    }

    std::cout << "[Сервер] Отправка уведомления клиентам..." << std::endl;
    manager.broadcastMessage("[Сервер] Сервер завершает работу.\r\n", INVALID_SOCKET);
    manager.closeAllSockets();

    cleanupWinsock();
    std::cout << "[Сервер] Работа завершена." << std::endl;
}