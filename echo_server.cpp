#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <cstdlib>

#pragma comment(lib, "ws2_32.lib")

const int DEFAULT_PORT = 8080;
const int BUFFER_SIZE = 4096;

bool initializeWinsock(){
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if(result != 0){
        std::cerr << "Ошибка WSAStartup: " << result << std::endl;
        return false;
    }
    return true;
}

SOCKET createServerSocket(int port){
    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(listenSocket == INVALID_SOCKET){
        std::cerr << "Ошибка socket: " << WSAGetLastError() << std::endl;
        return INVALID_SOCKET;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if(bind(listenSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) == SOCKET_ERROR){
        std::cerr << "Ошибка bind: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        return INVALID_SOCKET;
    }

    if(listen(listenSocket, 5) == SOCKET_ERROR){
        std::cerr << "Ошибка listen: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        return INVALID_SOCKET;
    }

    return listenSocket;
}

int main(){
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    if(!initializeWinsock()){
        return 1;
    }

    SOCKET listenSocket = createServerSocket(DEFAULT_PORT);
    if(listenSocket == INVALID_SOCKET){
        WSACleanup();
        return 1;
    }

    std::cout << "Сервер запущен на порту " << DEFAULT_PORT << ". Ожидание подключения...\n";

    sockaddr_in clientAddr;
    int clientAddrSize = sizeof(clientAddr);
    SOCKET clientSocket = accept(listenSocket, reinterpret_cast<sockaddr*>(&clientAddr), &clientAddrSize);
    if(clientSocket == INVALID_SOCKET){
        std::cerr << "Ошибка accept: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(clientAddr.sin_addr), clientIP, INET_ADDRSTRLEN);
    std::cout << "Подключился клиент: " << clientIP << ":" << ntohs(clientAddr.sin_port) << std::endl;

    char buffer[BUFFER_SIZE];
    int bytesReceived;
    bool running = true;

    while(running){
        bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
        if(bytesReceived == SOCKET_ERROR){
            std::cerr << "Ошибка recv: " << WSAGetLastError() << std::endl;
            break;
        }
        else if(bytesReceived == 0){
            std::cout << "Клиент отключился.\n";
            break;
        }

        buffer[bytesReceived] = '\0';
        std::string message(buffer);

        if(message == "exit"){
            std::cout << "Получена команда exit. Завершаем соединение.\n";
            break;
        }

        int bytesSent = send(clientSocket, buffer, bytesReceived, 0);
        if(bytesSent == SOCKET_ERROR){
            std::cerr << "Ошибка send: " << WSAGetLastError() << std::endl;
            break;
        }
        std::cout << "Эхо: " << message << std::endl;
    }

    closesocket(clientSocket);
    closesocket(listenSocket);
    WSACleanup();

    std::cout << "Сервер завершил работу.\n";

    system("pause");
    return 0;
}