#pragma once
#include <winsock2.h>
#include <string>

bool initializeWinsock();
SOCKET connectToServer(const std::string& ip, int port);
void cleanupWinsock();