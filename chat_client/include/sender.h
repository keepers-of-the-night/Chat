#pragma once
#include <winsock2.h>
#include <atomic>
#include <string>

void senderThread(SOCKET sock, std::atomic<bool>& running);