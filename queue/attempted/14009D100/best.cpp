#include <string.h>
#pragma intrinsic(strlen)

struct StringView_1401EB9D0
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
int sub_00000001400A3940(char* szBuffer, const char* szFormat, ...);   // 0x00000001400A3940
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
// iblis: differs strlcat takes a size_t size and returns the wanted length

template <unsigned long long N>
inline void StrCopy(char* szDest, const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    unsigned long long nCopy = nLength < N - 1 ? nLength : N - 1;
    memcpy(szDest, szSource, nCopy);
    szDest[nCopy] = 0;
}

// Puts the color code for nColor in front of the text, in place.
// 0x000000014009D100
char* sub_000000014009D100(char* szText, int nColor)
{
    if (*szText)
    {
        char szBuffer[1024];
        char szColor[8];
        const StringView_1401EB9D0 tName = { "colorcode", 9 };
        StrCopy<1024>(szBuffer, static_cast<const char*>(sub_00000001404C3C50(&tName)));
        sub_00000001400A3940(szColor, "%c", static_cast<char>(nColor + '0'));
        sub_0000000140BC5F20(szBuffer, 1024, szColor);
        sub_0000000140BC5F20(szBuffer, 1024, szText);
        StrCopy<1024>(szText, szBuffer);
    }
    return szText;
}
