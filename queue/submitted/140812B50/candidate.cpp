extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530
int sub_000000014157A8FC(const char* szString1, const char* szString2, unsigned long long nCount);   // 0x000000014157A8FC
#include <string.h>
extern const char g_0000000141718DA8[8];   // 0x0000000141718DA8
void sub_00000001407FE910(int* pValue, const char* pText, unsigned int* pLength);   // 0x00000001407FE910

// 0x0000000140812B50
int sub_0000000140812B50(const char* pText, int* pVersion)
{
    if (!pText)
        return 0;
    char szKey[8];
    memcpy(szKey, g_0000000141718DA8, 8);
    if (sub_000000014157A8FC(pText, szKey, 7))
        return 0;
    const char* p = pText + 7;
    while (g_0000000141DE7530[(unsigned char)*p] & 0x40)
        ++p;
    if (*p != '=')
        return 0;
    ++p;
    while (g_0000000141DE7530[(unsigned char)*p] & 0x40)
        ++p;
    unsigned int nLength = 0;
    int nValue;
    sub_00000001407FE910(&nValue, p, &nLength);
    if (!nLength)
        return 0;
    const char* pEnd = p + nLength;
    while (g_0000000141DE7530[(unsigned char)*pEnd] & 0x40)
        ++pEnd;
    if (*pEnd != ';')
        return 0;
    *pVersion = nValue;
    return (int)(pEnd - pText) + 1;
}
