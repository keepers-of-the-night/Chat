#pragma once
#include <winsock2.h>
#include "client_manager.h"

void clientHandler(SOCKET clientSocket, sockaddr_in clientAddr, ClientManager& manager);