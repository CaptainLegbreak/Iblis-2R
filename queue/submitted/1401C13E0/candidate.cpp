#include <string.h>
#include <stdlib.h>

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

extern void* g_00000001419018F8;   // 0x00000001419018F8

void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
void* StrGetStringByKey(const StringView_1401A9400* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses
int sub_000000014016A0F0(char* szBuffer, const char* szFormat, ...);   // 0x000000014016A0F0
char const* sub_0000000140B4BAA0(char const*, char const*);   // 0x0000000140B4BAA0
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80

inline unsigned long long StringCopy(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    if (nSize > 0)
    {
        --nSize;
        unsigned long long nCopy = nLength < nSize ? nLength : nSize;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return nLength;
}
template <unsigned long long N> inline unsigned long long StringCopy(char (&szDest)[N], const char* szSource)
{
    return StringCopy(szDest, N, szSource);
}
template <unsigned long long N> inline unsigned long long StringAppend(char (&szDest)[N], const char* szSource)
{
    return sub_0000000140B4BB80(szDest, N, szSource);
}
inline const char* STRINGS_Get(unsigned short nId) { return (const char*)sub_0000000140477C70(nId, g_00000001419018F8); }
inline StringView_1401A9400 MakeView(const char* sz)
{
    StringView_1401A9400 t;
    t.pData = sz;
    t.nSize = strlen(sz);
    return t;
}

// Appends "<value>[.<tenth>] <unit>" and a line end: the first text for exactly one, the second otherwise (0x1506: none of its own).
// 0x00000001401C13E0
void sub_00000001401C13E0(char (&szOut)[2048], unsigned short nOne, unsigned short nMany, int nValue, int nDivisor)
{
    char szFormat[256];
    char szText[256];
    char* pFound = nullptr;
    if (nValue == 0)
        return;
    if (nDivisor == 0)
        nDivisor = 1;
    int nWhole = nValue / nDivisor;
    int nTenth = abs(nValue % nDivisor * 10 / nDivisor);
    if (nWhole == 1 && nTenth == 0)
        StringCopy(szFormat, STRINGS_Get(nOne));
    else if (nMany == 0x1506)
        StringCopy(szFormat, STRINGS_Get(nOne));
    else
        StringCopy(szFormat, STRINGS_Get(nMany));

    if (nTenth == 0)
        sub_000000014016A0F0(szText, szFormat, nWhole);
    else
    {
        char szTail[256] = ".%d";
        pFound = (char*)sub_0000000140B4BAA0(szFormat, "%d");
        if (pFound)
        {
            pFound += strlen("%d");
            StringAppend(szTail, pFound);
            StringCopy(pFound, 256, szTail);
        }
        sub_000000014016A0F0(szText, szFormat, nWhole, nTenth);
    }
    StringAppend(szOut, szText);
    StringView_1401A9400 tName = MakeView("newline");
    StringAppend(szOut, (const char*)StrGetStringByKey(&tName));
}
