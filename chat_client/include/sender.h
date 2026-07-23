#pragma once
#include <winsock2.h>
#include <atomic>

void senderThread(SOCKET sock, std::atomic<bool>& running);