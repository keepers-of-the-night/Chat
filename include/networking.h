#pragma once
#include <winsock2.h>
#include <string>

bool initializeWinsock();
SOCKET createServerSocket(int port);
void cleanupWinsock();