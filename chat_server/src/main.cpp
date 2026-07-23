#include "server.h"
#include <windows.h>
#include <cstdlib>

int main()
{
    system("chcp 65001 > nul");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const int DEFAULT_PORT = 8080;
    runServer(DEFAULT_PORT);
    return 0;
}