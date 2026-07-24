#include "receiver.h"
#include "utils.h"
#include <atomic>
#include <iostream>
#include <windows.h>

extern std::wstring inputBuffer;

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
            printWide(L"\r\n[Сервер] Соединение закрыто сервером.");
            break;
        }
        buffer[bytesReceived] = '\0';

        int wideSize = MultiByteToWideChar(CP_UTF8, 0, buffer, bytesReceived, NULL, 0);
        std::wstring wideMsg(wideSize, 0);
        MultiByteToWideChar(CP_UTF8, 0, buffer, bytesReceived, &wideMsg[0], wideSize);

        if(!inputBuffer.empty())
        {
            std::wstring savedInput = inputBuffer;

            printWide(L"\r");
            for(size_t i = 0; i < savedInput.size(); ++i)
                printWide(L" ");
            printWide(L"\r");

            inputBuffer.clear();

            printWide(L"\r\n" + wideMsg);

            printWide(L"\r\n" + savedInput);

            inputBuffer = savedInput;
        }
        else
        {
            printWide(L"\r\n" + wideMsg);
        }
    }
    running = false;
}