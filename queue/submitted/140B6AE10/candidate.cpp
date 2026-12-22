#include <stdlib.h>
#include <string.h>

extern const char g_00000001416A9258[];   // 0x00000001416A9258

// Writes bytes as lower-case hex text; an empty text when they don't fit.
inline void HexText_140B6AE10(char* szOut, long long nCapacity, const unsigned char* pSource, long long nSize)
{
    if (szOut)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity;
        unsigned long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || (long long)(pEnd - pOut) < 2)
                break;
            const unsigned long long nByte = pSource[i];
            ++i;
            *pOut++ = g_00000001416A9258[nByte >> 4];
            *pOut++ = g_00000001416A9258[nByte & 15];
        }
        if (pOut != szOut + nSize * 2)
            *szOut = 0;
        else
            *pOut = 0;
    }
}

void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
unsigned long sub_0000000140BC6340(const char* szPath);   // 0x0000000140BC6340

// Deletes a cache file: its name is the key in big-endian hex plus ".lru".
// 0x0000000140B6AE10
void sub_0000000140B6AE10(unsigned long long nKey, const char* szFolder)
{
    if (nKey == 0)
        return;
    const unsigned long long nSwapped = _byteswap_uint64(nKey);
    char szName[0x15];
    HexText_140B6AE10(szName, 20, (const unsigned char*)&nSwapped, 8);
    memcpy(szName + 16, ".lru", 5);
    char szPath[0x30C];
    sub_0000000140BC6E70(szPath, sizeof(szPath), szFolder, szName);
    sub_0000000140BC6340(szPath);
}
