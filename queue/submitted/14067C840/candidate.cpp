// Formats text with an int and a string given as "%0" and "%1" in either order: the two markers become %d and %s
// and the arguments go in the order the markers appear.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

int sub_00000001400E7CB0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400E7CB0

extern char g_0000000141EF6970[];   // 0x0000000141EF6970

static inline bool IsConversion_14067C840(char c)
{
    return c == 'A' || c == 'C' || c == 'E' || c == 'F' || c == 'G' || c == 'X' || c == 'a' || c == 'c' || c == 'd' || c == 'e' || c == 'f' || c == 'g' || c == 'i' || c == 'n' || c == 'o' || c == 'p' || c == 's' || c == 'u' || c == 'x';
}

static inline bool IsFlag_14067C840(char c)
{
    return c == ' ' || c == '#' || c == '+' || c == '-' || c == '.';
}

static inline bool IsSize_14067C840(char c)
{
    return c == 'I' || c == 'L' || c == 'h' || c == 'j' || c == 'l' || c == 'q' || c == 't' || c == 'w' || c == 'z';
}

static __forceinline char* FindMarker_14067C840(char* pText, char nDigit)
{
    char* pFound = nullptr;
    char* p = pText;
    bool bPercent = false;
    for (; p != nullptr && *p != '\0'; ++p)
    {
        char c = *p;
        if (c == '%')
            bPercent = !bPercent;
        else if (IsConversion_14067C840(c))
            bPercent = false;
        else if (IsFlag_14067C840(c) || IsSize_14067C840(c))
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

// 0x000000014067C840
void sub_000000014067C840(void* pOut, int nUnused, const char* szFormat, int nValue, const char* szText)
{
    unsigned long long nLength = strlen(szFormat);
    nLength = nLength < 0x3FF ? nLength : 0x3FF;
    memcpy(g_0000000141EF6970, szFormat, nLength);
    g_0000000141EF6970[nLength] = '\0';

    char* pValue = FindMarker_14067C840(g_0000000141EF6970, '0');
    char* pText = FindMarker_14067C840(g_0000000141EF6970, '1');
    if (pValue == nullptr && pText == nullptr)
        sub_00000001400E7CB0(pOut, (void*)0x100, g_0000000141EF6970, nValue, szText);
    else if (pValue != nullptr && pText != nullptr)
    {
        *pValue = 'd';
        *pText = 's';
        if (pValue < pText)
            sub_00000001400E7CB0(pOut, (void*)0x100, g_0000000141EF6970, nValue, szText);
        else
            sub_00000001400E7CB0(pOut, (void*)0x100, g_0000000141EF6970, szText, nValue);
    }
}
