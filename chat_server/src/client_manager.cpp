#include "client_manager.h"
#include <algorithm>
#include <iostream>

void ClientManager::addClient(SOCKET sock, const std::string& addr)
{
    std::unique_lock<std::shared_mutex> lock(mtx);
    clients.push_back({sock, addr, addr});
}

void ClientManager::removeClient(SOCKET sock)
{
    std::unique_lock<std::shared_mutex> lock(mtx);
    auto it = std::find_if(clients.begin(), clients.end(),
        [sock](const ClientInfo& c) { return c.socket == sock; });
    if(it != clients.end()) clients.erase(it);
}

void ClientManager::broadcastMessage(const std::string& message, SOCKET senderSocket)
{
    std::vector<ClientInfo> snapshot;
    {
        std::shared_lock<std::shared_mutex> lock(mtx);
        snapshot = clients;
    }
    for(const auto& client : snapshot)
    {
        if(client.socket != senderSocket)
        {
            send(client.socket, message.c_str(), static_cast<int>(message.size()), 0);
        }
    }
}

bool ClientManager::sendPrivateMessage(const std::string& targetNick, const std::string& message, SOCKET senderSocket)
{
    std::shared_lock<std::shared_mutex> lock(mtx);
    for(const auto& client : clients)
    {
        if(client.nickname == targetNick)
        {
            std::string fullMsg = "[ЛС от " + getNickname(senderSocket) + "] " + message + "\r\n";
            send(client.socket, fullMsg.c_str(), static_cast<int>(fullMsg.size()), 0);
            return true;
        }
    }
    return false;
}

bool ClientManager::changeNickname(SOCKET sock, const std::string& newNick)
{
    std::unique_lock<std::shared_mutex> lock(mtx);

    for(const auto& client : clients)
    {
        if(client.nickname == newNick && client.socket != sock)
            return false;
    }
    for(auto& client : clients)
    {
        if(client.socket == sock)
        {
            client.nickname = newNick;
            return true;
        }
    }
    return false;
}

std::string ClientManager::getNickname(SOCKET sock) const
{
    std::shared_lock<std::shared_mutex> lock(mtx);
    for(const auto& client : clients)
    {
        if(client.socket == sock)
            return client.nickname;
    }
    return "unknown";
}

bool ClientManager::isNicknameTaken(const std::string& nick) const
{
    std::shared_lock<std::shared_mutex> lock(mtx);
    for(const auto& client : clients)
    {
        if(client.nickname == nick)
            return true;
    }
    return false;
}

void ClientManager::closeAllSockets()
{
    std::unique_lock<std::shared_mutex> lock(mtx);
    for(auto& client : clients)
    {
        closesocket(client.socket);
    }
    clients.clear();
}