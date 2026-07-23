#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <mutex>
#include <algorithm>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <cstdlib>

#pragma comment(lib, "ws2_32.lib")

const int DEFAULT_PORT = 8080;
const int BUFFER_SIZE = 4096;

std::vector<SOCKET> clients;
std::mutex clientsMutex;

bool initializeWinsock()
{
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2,2), &wsaData);
    if(result != 0)
    {
        std::cerr << "Ошибка WSAStartup: " << result << std::endl;
        return false;
    }
    return true;
}

SOCKET createServerSocket(int port)
{
    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(listenSocket == INVALID_SOCKET)
    {
        std::cerr << "Ошибка socket: " << WSAGetLastError() << std::endl;
        return INVALID_SOCKET;
    }
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);
    if(bind(listenSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) == SOCKET_ERROR)
    {
        std::cerr << "Ошибка bind: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        return INVALID_SOCKET;
    }
    if(listen(listenSocket, 5) == SOCKET_ERROR)
    {
        std::cerr << "Ошибка listen: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        return INVALID_SOCKET;
    }
    return listenSocket;
}

void broadcastMessage(const std::string& message, SOCKET senderSocket)
{
    std::lock_guard<std::mutex> lock(clientsMutex);
    for(SOCKET sock : clients)
    {
        if(sock != senderSocket)
        {
            send(sock, message.c_str(), static_cast<int>(message.size()), 0);
        }
    }
}

std::string filterTelnetData(const char* data, int len)
{
    std::string result;
    int i = 0;
    while(i < len)
    {
        unsigned char ch = data[i];
        if(ch == 0xFF)
        {
            i += 3;
            continue;
        }
        if((ch >= 32 && ch <= 126) || ch == '\r' || ch == '\n')
        {
            result.push_back(static_cast<char>(ch));
        }
        ++i;
    }
    return result;
}

void clientHandler(SOCKET clientSocket, sockaddr_in clientAddr)
{
    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(clientAddr.sin_addr), clientIP, INET_ADDRSTRLEN);
    std::cout << "Подключился клиент: " << clientIP << ":" << ntohs(clientAddr.sin_port) << std::endl;

    {
        std::lock_guard<std::mutex> lock(clientsMutex);
        clients.push_back(clientSocket);
    }

    std::string welcomeMsg = "[Сервер] " + std::string(clientIP) + " присоединился к чату.\r\n";
    broadcastMessage(welcomeMsg, clientSocket);

    char buffer[BUFFER_SIZE];
    std::string inputBuffer;
    bool running = true;

    while(running)
    {
        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
        if(bytesReceived == SOCKET_ERROR)
        {
            std::cerr << "Ошибка recv от " << clientIP << ": " << WSAGetLastError() << std::endl;
            break;
        }
        else if(bytesReceived == 0)
        {
            std::cout << "Клиент " << clientIP << " отключился." << std::endl;
            break;
        }

        std::string clean = filterTelnetData(buffer, bytesReceived);
        if(clean.empty()) continue;

        inputBuffer.append(clean);

        size_t pos;
        while((pos = inputBuffer.find('\n')) != std::string::npos)
        {
            std::string line = inputBuffer.substr(0, pos);
            if(!line.empty() && line.back() == '\r')
                line.pop_back();
            inputBuffer.erase(0, pos + 1);

            if(!line.empty())
            {
                if(line == "exit")
                {
                    std::cout << "Клиент " << clientIP << " запросил exit." << std::endl;
                    running = false;
                    break;
                }

                std::string fullMsg = "[" + std::string(clientIP) + "] " + line + "\r\n";
                broadcastMessage(fullMsg, clientSocket);
            }
        }
    }

    {
        std::lock_guard<std::mutex> lock(clientsMutex);
        auto it = std::find(clients.begin(), clients.end(), clientSocket);
        if(it != clients.end()) clients.erase(it);
    }

    std::string leaveMsg = "[Сервер] " + std::string(clientIP) + " покинул чат.\r\n";
    broadcastMessage(leaveMsg, clientSocket);

    closesocket(clientSocket);
    std::cout << "Поток для клиента " << clientIP << " завершён." << std::endl;
}

int main()
{
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    if(!initializeWinsock())
        return 1;

    SOCKET listenSocket = createServerSocket(DEFAULT_PORT);
    if(listenSocket == INVALID_SOCKET)
    {
        WSACleanup();
        return 1;
    }

    std::cout << "Чат-сервер запущен на порту " << DEFAULT_PORT << ". Ожидание подключений..." << std::endl;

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
        std::thread clientThread(clientHandler, clientSocket, clientAddr);
        clientThread.detach();
    }

    closesocket(listenSocket);
    WSACleanup();
    std::cout << "Сервер завершил работу." << std::endl;
    system("pause");
    return 0;
}