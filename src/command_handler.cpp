#include "command_handler.h"
#include <iostream>
#include <sstream>

bool handleCommand(const std::string& input, SOCKET clientSocket, ClientManager& manager)
{
    if(input.empty()) return false;

    if(input[0] == '/')
    {
        std::istringstream iss(input);
        std::string cmd;
        iss >> cmd;

        if(cmd == "/nick")
        {
            std::string newNick;
            if(iss >> newNick)
            {
                std::string oldNick = manager.getNickname(clientSocket);
                if(manager.changeNickname(clientSocket, newNick))
                {
                    std::string msg = "[Сервер] Ваш ник изменён на " + newNick + "\r\n";
                    send(clientSocket, msg.c_str(), static_cast<int>(msg.size()), 0);
                    std::string broadcastMsg = "[Сервер] " + oldNick + " теперь известен как " + newNick + "\r\n";
                    manager.broadcastMessage(broadcastMsg, clientSocket);
                }
                else
                {
                    std::string msg = "[Сервер] Ник " + newNick + " уже занят.\r\n";
                    send(clientSocket, msg.c_str(), static_cast<int>(msg.size()), 0);
                }
            }
            else
            {
                std::string msg = "[Сервер] Использование: /nick <имя>\r\n";
                send(clientSocket, msg.c_str(), static_cast<int>(msg.size()), 0);
            }
            return false;
        }
        else if(cmd == "/msg")
        {
            std::string targetNick, text;
            if(iss >> targetNick)
            {
                std::getline(iss, text);
                if(!text.empty() && text[0] == ' ') text.erase(0,1);
                if(!text.empty())
                {
                    if(manager.sendPrivateMessage(targetNick, text, clientSocket))
                    {
                        std::string confirm = "[Вы] -> " + targetNick + ": " + text + "\r\n";
                        send(clientSocket, confirm.c_str(), static_cast<int>(confirm.size()), 0);
                    }
                    else
                    {
                        std::string msg = "[Сервер] Пользователь " + targetNick + " не найден.\r\n";
                        send(clientSocket, msg.c_str(), static_cast<int>(msg.size()), 0);
                    }
                }
                else
                {
                    std::string msg = "[Сервер] Использование: /msg <ник> <текст>\r\n";
                    send(clientSocket, msg.c_str(), static_cast<int>(msg.size()), 0);
                }
            }
            else
            {
                std::string msg = "[Сервер] Использование: /msg <ник> <текст>\r\n";
                send(clientSocket, msg.c_str(), static_cast<int>(msg.size()), 0);
            }
            return false;
        }
        else if(cmd == "/help")
        {
            std::string msg = 
                "[Сервер] Доступные команды:\r\n"
                "  /nick <имя>     - сменить ник\r\n"
                "  /msg <ник> <текст> - личное сообщение\r\n"
                "  /help           - показать эту подсказку\r\n"
                "  /exit           - выйти из чата\r\n";
            send(clientSocket, msg.c_str(), static_cast<int>(msg.size()), 0);
            return false;
        }
        else if(cmd == "/exit")
        {
            return true;
        }
        else
        {
            std::string msg = "[Сервер] Неизвестная команда. Доступны: /nick, /msg, /help, /exit\r\n";
            send(clientSocket, msg.c_str(), static_cast<int>(msg.size()), 0);
            return false;
        }
    }
    return false;
}