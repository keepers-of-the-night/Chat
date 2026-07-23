#include "utils.h"

std::string filterTelnetData(const char* data, int len)
{
    std::string result;
    int i = 0;
    while(i < len)
    {
        unsigned char ch = data[i];
        if(ch == 0xFF)
        {
            i += 3;
            continue;
        }
        if((ch >= 32 && ch <= 126) || ch == '\r' || ch == '\n' || ch >= 128)
        {
            result.push_back(static_cast<char>(ch));
        }
        ++i;
    }
    return result;
}