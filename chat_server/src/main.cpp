#include "server.h"
#include <windows.h>
#include <cstdlib>
#include <atomic>
#include <iostream>

std::atomic<bool> serverRunning(true);
SOCKET g_listenSocket = INVALID_SOCKET;

BOOL WINAPI consoleCtrlHandler(DWORD dwCtrlType)
{
    if(dwCtrlType == CTRL_C_EVENT || dwCtrlType == CTRL_BREAK_EVENT)
    {
        std::cout << "\n[Сервер] Получен сигнал завершения (Ctrl+C). Остановка..." << std::endl;
        serverRunning = false;
        if(g_listenSocket != INVALID_SOCKET)
        {
            closesocket(g_listenSocket);
            g_listenSocket = INVALID_SOCKET;
        }
        return TRUE;
    }
    return FALSE;
}

int main()
{
    system("chcp 65001 > nul");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    if(!SetConsoleCtrlHandler(consoleCtrlHandler, TRUE))
    {
        std::cerr << "Не удалось установить обработчик Ctrl+C." << std::endl;
    }

    runServer(8080);
    return 0;
}