#include <string.h>
struct Locale_141E29C80
{
    char unk0x00[0x98];
    char szCountry[4];                      // 0x98
    char unk0x9C[0x0C];
};

extern Locale_141E29C80 g_0000000141E29C80[];   // 0x0000000141E29C80
// iblis: differs the tree's char array is the same table; it holds 0xA8-byte locale records
int sub_00000001407B8670(char* pBuffer, const char* pFormat, ...);   // 0x00000001407B8670

inline bool IsUpper(int c) { return !(c < 'A' || c > 'Z'); }
inline unsigned char ToLower(int c)
{
    return (unsigned char)(IsUpper(c) ? c + 0x20 : c);
}
__forceinline int CompareNoCase(const char* szA, const char* szB)
{
    int a, b;
    do
    {
        a = ToLower(*szA++);
        b = ToLower(*szB++);
    } while (a && a == b);
    return a - b;
}
template <unsigned long long N>
inline void CopyString(char (&szDest)[N], const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    unsigned long long nCopy = N - 1;
    if (nLength < nCopy)
        nCopy = nLength;
    memcpy(szDest, szSource, nCopy);
    szDest[nCopy] = 0;
}

// Stores the country code of locale nIndex: a two-letter code as it is, and the three-letter codes of Britain and Korea
// as their two-letter ones.
// 0x00000001407C5BF0
void sub_00000001407C5BF0(unsigned int nIndex, const char* szCountry, int nLength)
{
    Locale_141E29C80* pLocale = &g_0000000141E29C80[nIndex];
    if (!pLocale)
        return;
    if (nLength == 2)
        CopyString(pLocale->szCountry, szCountry);
    else if (nLength == 3)
    {
        if (CompareNoCase(szCountry, "GBR") == 0)
            sub_00000001407B8670(pLocale->szCountry, "GB");
        else if (CompareNoCase(szCountry, "KOR") == 0)
            sub_00000001407B8670(pLocale->szCountry, "KR");
    }
}
