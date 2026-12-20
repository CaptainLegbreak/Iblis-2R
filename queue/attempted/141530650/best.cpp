// jsoncpp's valueToString(double): "%#.16g", then trailing zeroes after the decimal point cut down to one.
#include <cstring>

struct String_1407C3660;
String_1407C3660* sub_00000001407C3660(String_1407C3660* pThis, const char* pData, unsigned long long nSize);   // 0x00000001407C3660
int sub_000000014144F4E0(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, ...);   // 0x000000014144F4E0

struct String_141530650
{
    char aBuffer[16];                       // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    String_141530650(const char* sz)
    {
        nSize = 0;
        nCapacity = 15;
        aBuffer[0] = 0;
        sub_00000001407C3660(reinterpret_cast<String_1407C3660*>(this), sz, strlen(sz));
    }
};

// 0x0000000141530650
String_141530650 sub_0000000141530650(double value)
{
    char buffer[32];
    sub_000000014144F4E0(buffer, sizeof(buffer), "%#.16g", value);
    char* ch = buffer + strlen(buffer) - 1;
    if (*ch != '0')
        return buffer;
    while (ch > buffer && *ch == '0')
        --ch;
    char* last_nonzero = ch;
    while (ch >= buffer)
    {
        switch (*ch)
        {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            --ch;
            continue;
        case '.':
            *(last_nonzero + 2) = '\0';
            return buffer;
        default:
            return buffer;
        }
    }
    return buffer;
}
