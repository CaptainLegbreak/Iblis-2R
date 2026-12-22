#include <string.h>

int sub_00000001400E7CB0(void* pOut, void* pSize, const char* szFormat, ...);   // 0x00000001400E7CB0
extern char g_0000000141EF6970[0x400];   // 0x0000000141EF6970

__forceinline bool IsConversion(char c)
{
    return c == 'A' || c == 'C' || c == 'E' || c == 'F' || c == 'G' || c == 'X' || c == 'a' || c == 'c' || c == 'd' || c == 'e' || c == 'f' || c == 'g' || c == 'i' || c == 'n' || c == 'o' || c == 'p' || c == 's' || c == 'u' || c == 'x';
}
__forceinline bool IsFlag(char c)
{
    return c == ' ' || c == '#' || c == '+' || c == '-' || c == '.';
}
__forceinline bool IsLength(char c)
{
    return c == 'I' || c == 'L' || c == 'h' || c == 'j' || c == 'l' || c == 'q' || c == 't' || c == 'w' || c == 'z';
}

// Finds the digit that stands for an argument's number in a conversion such as %0.
__forceinline char* FindArgument(char* p, char cDigit)
{
    char* pFound = nullptr;
    bool bInside = false;
    for (; p; ++p)
    {
        const char c = *p;
        if (!c)
            break;
        if (c == '%')
            bInside = !bInside;
        else if (IsConversion(c))
            bInside = false;
        else if (IsFlag(c) || IsLength(c))
            continue;
        else if (c >= '0' && c <= '9')
        {
            if (bInside && c == cDigit)
            {
                pFound = p;
                break;
            }
            bInside = false;
        }
        else if (bInside)
            bInside = false;
    }
    return pFound;
}

// Formats three values into a buffer. The text may name them by number (%0, %1, %2) to give them another order; the numbers
// are then changed to the conversions of the values' types.
// 0x000000014067D4C0
void sub_000000014067D4C0(char* szOut, void* pUnused, const char* szFormat, const char* t0, const char* t1, const char* t2)
{
    unsigned long long nLength = strlen(szFormat);
    nLength = nLength < sizeof(g_0000000141EF6970) - 1 ? nLength : sizeof(g_0000000141EF6970) - 1;
    memcpy(g_0000000141EF6970, szFormat, nLength);
    char* const pEnd = g_0000000141EF6970 + nLength;
    *pEnd = 0;
    char* const p0 = FindArgument(g_0000000141EF6970, '0');
    char* const p1 = FindArgument(g_0000000141EF6970, '1');
    char* const p2 = FindArgument(g_0000000141EF6970, '2');
    if (!p0 && !p1 && !p2)
        sub_00000001400E7CB0(szOut, reinterpret_cast<void*>(256), g_0000000141EF6970, t0, t1, t2);
    else if (p0 && p1 && p2)
    {
        *p0 = 's';
        *p1 = 's';
        *p2 = 's';
        if (p0 < p1 && p1 < p2)
            sub_00000001400E7CB0(szOut, reinterpret_cast<void*>(256), g_0000000141EF6970, t0, t1, t2);
        else if (p0 < p2 && p2 < p1)
            sub_00000001400E7CB0(szOut, reinterpret_cast<void*>(256), g_0000000141EF6970, t0, t2, t1);
        else if (p1 < p0 && p0 < p2)
            sub_00000001400E7CB0(szOut, reinterpret_cast<void*>(256), g_0000000141EF6970, t1, t0, t2);
        else if (p1 < p2 && p2 < p0)
            sub_00000001400E7CB0(szOut, reinterpret_cast<void*>(256), g_0000000141EF6970, t1, t2, t0);
        else if (p2 < p0 && p0 < p1)
            sub_00000001400E7CB0(szOut, reinterpret_cast<void*>(256), g_0000000141EF6970, t2, t0, t1);
        else if (p2 < p1 && p1 < p0)
            sub_00000001400E7CB0(szOut, reinterpret_cast<void*>(256), g_0000000141EF6970, t2, t1, t0);
    }
}
