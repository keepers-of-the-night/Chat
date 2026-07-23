#include "server.h"
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const int DEFAULT_PORT = 8080;
    runServer(DEFAULT_PORT);
    return 0;
}