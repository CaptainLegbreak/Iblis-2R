// Small-buffer string constructor from a C string.

#include <cstring>

class String_00000001407529B0
{
public:
    String_00000001407529B0(const char* szText);
    String_00000001407529B0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// 0x00000001407529B0
String_00000001407529B0::String_00000001407529B0(const char* szText)
    : nSize(0), nCapacity(15)
{
    aBuffer[0] = 0;
    Assign(szText, strlen(szText));
}
