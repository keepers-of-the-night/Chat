#include "sender.h"
#include "utils.h"
#include <string>
#include <vector>
#include <windows.h>
#include <conio.h>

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
    inputBuffer.clear();
    while(running)
    {
        wint_t ch = _getwch();
        if(!running) break;
        if(ch == L'\r')
        {
            if(!inputBuffer.empty())
            {
                std::string utf8input = wstringToUtf8(inputBuffer);
                std::string toSend = utf8input + "\r\n";
                send(sock, toSend.c_str(), (int)toSend.size(), 0);
                inputBuffer.clear();
                printWide(L"\r\n");
            }
            else
            {
                printWide(L"\r\n");
            }
        }
        else if(ch == L'\b' || ch == 127)
        {
            if(!inputBuffer.empty())
            {
                inputBuffer.pop_back();
                printWide(L"\b \b");
            }
        }
        else if(ch >= 32 && ch < 0xD800)
        {
            inputBuffer.push_back(ch);
            printWide(std::wstring(1, ch));
        }
    }
}