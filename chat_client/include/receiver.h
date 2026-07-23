#pragma once
#include <winsock2.h>
#include <atomic>

void receiverThread(SOCKET sock, std::atomic<bool>& running);