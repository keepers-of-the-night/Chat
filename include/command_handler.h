#pragma once
#include <string>
#include <winsock2.h>
#include "client_manager.h"

bool handleCommand(const std::string& input, SOCKET clientSocket, ClientManager& manager);