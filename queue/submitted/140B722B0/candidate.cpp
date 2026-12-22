#include <stdlib.h>
#include <string.h>

extern const char g_00000001416A9258[];   // 0x00000001416A9258

// Writes bytes as lower-case hex text; an empty text when they don't fit.
inline void HexText_140B722B0(char* szOut, long long nCapacity, const unsigned char* pSource, long long nSize)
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

// The file name of an index table: its number as one hex digit and its version as eight, then ".idx".
// The second parameter is never read, and the call in 0x140B72EC0 sets nothing for it.
// 0x0000000140B722B0
void sub_0000000140B722B0(char* szOut, unsigned int nUnused, unsigned int nTable, unsigned int nVersion)
{
    szOut[0] = '0';
    szOut[1] = nTable < 16 ? g_00000001416A9258[nTable] : 0;
    const unsigned int nSwapped = _byteswap_ulong(nVersion);
    HexText_140B722B0(szOut + 2, 12, (const unsigned char*)&nSwapped, 4);
    memcpy(szOut + 10, ".idx", 5);
}
