// Formats text with an int, a string and two more ints given as "%0" to "%3": the markers become %d and %s, the first two
// may come in either order.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

int sub_00000001400E7CB0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400E7CB0

extern char g_0000000141EF6970[];   // 0x0000000141EF6970

static inline bool IsConversion_14067DDC0(char c)
{
    return c == 'A' || c == 'C' || c == 'E' || c == 'F' || c == 'G' || c == 'X' || c == 'a' || c == 'c' || c == 'd' || c == 'e' || c == 'f' || c == 'g' || c == 'i' || c == 'n' || c == 'o' || c == 'p' || c == 's' || c == 'u' || c == 'x';
}

static inline bool IsFlag_14067DDC0(char c)
{
    return c == ' ' || c == '#' || c == '+' || c == '-' || c == '.';
}

static inline bool IsSize_14067DDC0(char c)
{
    return c == 'I' || c == 'L' || c == 'h' || c == 'j' || c == 'l' || c == 'q' || c == 't' || c == 'w' || c == 'z';
}

static __forceinline char* FindMarker_14067DDC0(char* pText, char nDigit)
{
    char* p = pText;
    char* pFound = nullptr;
    bool bPercent = false;
    for (; p != nullptr && *p != '\0'; ++p)
    {
        char c = *p;
        if (c == '%')
            bPercent = !bPercent;
        else if (IsConversion_14067DDC0(c))
            bPercent = false;
        else if (IsFlag_14067DDC0(c) || IsSize_14067DDC0(c))
            ;
        else if (c >= '0' && c <= '9')
        {
            if (bPercent && c == nDigit)
            {
                pFound = p;
                break;
            }
            bPercent = false;
        }
        else if (bPercent)
            bPercent = false;
    }
    return pFound;
}

// 0x000000014067DDC0
void sub_000000014067DDC0(void* pOut, void* pSize, const char* szFormat, int nFirst, const char* szSecond, int nThird, int nFourth)
{
    unsigned long long nLength = strlen(szFormat);
    nLength = nLength < 0x3FF ? nLength : 0x3FF;
    memcpy(g_0000000141EF6970, szFormat, nLength);
    g_0000000141EF6970[nLength] = '\0';

    char* pFirst = FindMarker_14067DDC0(g_0000000141EF6970, '0');
    char* pSecond = FindMarker_14067DDC0(g_0000000141EF6970, '1');
    char* pThird = FindMarker_14067DDC0(g_0000000141EF6970, '2');
    char* pFourth = FindMarker_14067DDC0(g_0000000141EF6970, '3');
    pSize = (void*)0x100;                   // the linker folded this argument to a constant
    if (pFirst == nullptr && pSecond == nullptr && pThird == nullptr && pFourth == nullptr)
        sub_00000001400E7CB0(pOut, pSize, g_0000000141EF6970, nFirst, szSecond, nThird, nFourth);
    else if (pFirst != nullptr && pSecond != nullptr && pThird != nullptr && pFourth != nullptr && pFirst < pThird && pSecond < pThird && pThird < pFourth)
    {
        *pFirst = 'd';
        *pSecond = 's';
        *pThird = 'd';
        *pFourth = 'd';
        if (pFirst < pSecond)
            sub_00000001400E7CB0(pOut, pSize, g_0000000141EF6970, nFirst, szSecond, nThird, nFourth);
        else
            sub_00000001400E7CB0(pOut, pSize, g_0000000141EF6970, szSecond, nFirst, nThird, nFourth);
    }
}
