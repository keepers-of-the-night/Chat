#include "utils.h"
#include <windows.h>

std::wstring inputBuffer;

void printWide(const std::wstring& str)
{
    DWORD written;
    WriteConsoleW(GetStdHandle(STD_OUTPUT_HANDLE), str.c_str(), (DWORD)str.size(), &written, NULL);
}

void redrawInput()
{
    if(!inputBuffer.empty())
    {
        printWide(L"\r\n" + inputBuffer);
    }
    else
    {
        printWide(L"\r\n");
    }
}