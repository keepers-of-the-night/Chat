#pragma once
#include <string>
#include <windows.h>

extern std::wstring inputBuffer;

void printWide(const std::wstring& str);
void redrawInput();