#pragma once
#include <vector>
#include <mutex>
#include <string>
#include <winsock2.h>

struct ClientInfo
{
    SOCKET socket;
    std::string address;  // "IP:port"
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
private:
    std::vector<ClientInfo> clients;
    mutable std::mutex mtx;
};