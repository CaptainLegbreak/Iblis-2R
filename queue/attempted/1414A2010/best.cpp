// jsoncpp's valueToString(double): "%#.16g", then trailing zeroes after the decimal point cut down to one.
#include <cstring>

struct String_140752A90;
String_140752A90* sub_0000000140752A90(String_140752A90* pThis, const char* pData, unsigned long long nSize);   // 0x0000000140752A90
int sub_00000001413C0EA0(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, ...);   // 0x00000001413C0EA0

struct String_1414A2010
{
    char aBuffer[16];                       // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    String_1414A2010(const char* sz)
    {
        nSize = 0;
        nCapacity = 15;
        aBuffer[0] = 0;
        sub_0000000140752A90(reinterpret_cast<String_140752A90*>(this), sz, strlen(sz));
    }
};

// 0x00000001414A2010
String_1414A2010 sub_00000001414A2010(double value)
{
    char buffer[32];
    sub_00000001413C0EA0(buffer, sizeof(buffer), "%#.16g", value);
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
