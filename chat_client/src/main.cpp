#include "networking.h"
#include "receiver.h"
#include "sender.h"
#include <iostream>
#include <thread>
#include <atomic>
#include <windows.h>
#include <cstdlib>

int main(int argc, char* argv[])
{
    system("chcp 65001 > nul");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::string serverIP = "127.0.0.1";
    int serverPort = 8080;
    if(argc >= 2) serverIP = argv[1];
    if(argc >= 3) serverPort = std::stoi(argv[2]);

    if(!initializeWinsock()) return 1;

    SOCKET sock = connectToServer(serverIP, serverPort);
    if(sock == INVALID_SOCKET)
    {
        cleanupWinsock();
        return 1;
    }

    std::cout << "Подключено к серверу " << serverIP << ":" << serverPort << std::endl;
    std::cout << "Введите /exit для выхода." << std::endl;

    std::atomic<bool> running(true);

    std::thread recvThread(receiverThread, sock, std::ref(running));
    std::thread sendThread(senderThread, sock, std::ref(running));

    sendThread.join();
    running = false;

    if(recvThread.joinable())
        recvThread.join();

    closesocket(sock);
    cleanupWinsock();
    std::cout << "Клиент завершил работу." << std::endl;
    return 0;
}