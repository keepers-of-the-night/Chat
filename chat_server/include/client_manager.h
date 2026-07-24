#pragma once
#include <vector>
#include <shared_mutex>
#include <string>
#include <winsock2.h>

struct ClientInfo
{
    SOCKET socket;
    std::string address;
    std::string nickname;
};

class ClientManager
{
public:
    void addClient(SOCKET sock, const std::string& addr);
    void removeClient(SOCKET sock);
    void broadcastMessage(const std::string& message, SOCKET senderSocket);
    bool sendPrivateMessage(const std::string& targetNick, const std::string& message, SOCKET senderSocket);
    bool changeNickname(SOCKET sock, const std::string& newNick);
    std::string getNickname(SOCKET sock) const;
    bool isNicknameTaken(const std::string& nick) const;
    void closeAllSockets();

private:
    std::vector<ClientInfo> clients;
    mutable std::shared_mutex mtx;
};