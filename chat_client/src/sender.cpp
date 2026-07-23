#include "sender.h"
#include <string>
#include <vector>
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <iostream>

// Конвертация широкой строки (UTF-16) в UTF-8
std::string wstringToUtf8(const std::wstring& wstr)
{
    if(wstr.empty()) return std::string();
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), NULL, 0, NULL, NULL);
    std::vector<char> buffer(size_needed);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), buffer.data(), size_needed, NULL, NULL);
    return std::string(buffer.begin(), buffer.end());
}

void senderThread(SOCKET sock, std::atomic<bool>& running)
{
    // Переключаем ввод в широкий режим
    _setmode(_fileno(stdin), _O_U16TEXT);

    std::wstring winput;
    while(running && std::getline(std::wcin, winput))
    {
        if(!running) break;
        if(winput == L"/exit")
        {
            std::string exitCmd = "/exit\r\n";
            send(sock, exitCmd.c_str(), static_cast<int>(exitCmd.size()), 0);
            running = false;
            break;
        }
        if(!winput.empty())
        {
            std::string utf8input = wstringToUtf8(winput);
            std::string toSend = utf8input + "\r\n";
            send(sock, toSend.c_str(), static_cast<int>(toSend.size()), 0);
        }
    }
}