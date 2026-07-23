#include "client_handler.h"
#include "utils.h"
#include "command_handler.h"
#include <iostream>
#include <string>
#include <ws2tcpip.h>

const int BUFFER_SIZE = 4096;

void clientHandler(SOCKET clientSocket, sockaddr_in clientAddr, ClientManager& manager)
{
    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(clientAddr.sin_addr), clientIP, INET_ADDRSTRLEN);
    std::string addr = std::string(clientIP) + ":" + std::to_string(ntohs(clientAddr.sin_port));
    manager.addClient(clientSocket, addr);

    std::cout << "Подключился клиент: " << addr << std::endl;

    std::string welcomeMsg = "[Сервер] Добро пожаловать в чат! Ваш ник по умолчанию: " + addr + "\r\n";
    send(clientSocket, welcomeMsg.c_str(), static_cast<int>(welcomeMsg.size()), 0);

    std::string helpMsg = 
        "[Сервер] Доступные команды:\r\n"
        "  /nick <имя>     - сменить ник\r\n"
        "  /msg <ник> <текст> - личное сообщение\r\n"
        "  /exit           - выйти из чата\r\n"
        "  /help           - показать эту подсказку\r\n";
    send(clientSocket, helpMsg.c_str(), static_cast<int>(helpMsg.size()), 0);

    std::string joinMsg = "[Сервер] " + addr + " присоединился к чату.\r\n";
    manager.broadcastMessage(joinMsg, clientSocket);

    char buffer[BUFFER_SIZE];
    std::string inputBuffer;
    bool running = true;

    while(running)
    {
        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
        if(bytesReceived == SOCKET_ERROR)
        {
            std::cerr << "Ошибка recv от " << addr << ": " << WSAGetLastError() << std::endl;
            break;
        }
        else if(bytesReceived == 0)
        {
            std::cout << "Клиент " << addr << " отключился." << std::endl;
            break;
        }

        std::string clean(buffer, bytesReceived);
        if(clean.empty()) continue;
        
        std::cout << "[RAW] bytesReceived=" << bytesReceived << " : ";
        for(int i=0; i<bytesReceived; ++i)
            std::cout << std::hex << (unsigned int)(unsigned char)buffer[i] << " ";
        std::cout << std::dec << std::endl;

        std::cout << "[CLEAN] size=" << clean.size() << " : " << clean << std::endl;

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
                if(handleCommand(line, clientSocket, manager))
                {
                    running = false;
                    break;
                }
                else
                {
                    if(line[0] != '/')
                    {
                        std::string senderNick = manager.getNickname(clientSocket);
                        std::string fullMsg = "[" + senderNick + "] " + line + "\r\n";
                        manager.broadcastMessage(fullMsg, clientSocket);
                    }
                }
            }
        }
    }

    manager.removeClient(clientSocket);
    std::string leaveMsg = "[Сервер] " + addr + " покинул чат.\r\n";
    manager.broadcastMessage(leaveMsg, clientSocket);

    closesocket(clientSocket);
    std::cout << "Поток для клиента " << addr << " завершён." << std::endl;
}