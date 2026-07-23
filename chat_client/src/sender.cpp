#include "sender.h"
#include <iostream>

void senderThread(SOCKET sock, std::atomic<bool>& running)
{
    std::string input;
    while(running && std::getline(std::cin, input))
    {
        if(!running) break;
        if(input == "/exit")
        {
            std::string exitCmd = "/exit\r\n";
            send(sock, exitCmd.c_str(), static_cast<int>(exitCmd.size()), 0);
            running = false;
            break;
        }
        if(!input.empty())
        {
            std::string toSend = input + "\r\n";
            send(sock, toSend.c_str(), static_cast<int>(toSend.size()), 0);
        }
    }
}