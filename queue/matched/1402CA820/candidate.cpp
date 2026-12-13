#include "D2Assert.h"

struct Bits_1402CA820 { unsigned char* pData; };

extern int g_000000014165ABB0[]; // 0x000000014165ABB0

// 0x00000001402CA820
int sub_00000001402CA820(Bits_1402CA820* pBits, int nRow, int nColumn)
{
    D2_ASSERT(pBits);
    int nBit = nRow * 16 + nColumn;
    return (pBits->pData[nBit >> 3] & g_000000014165ABB0[nBit & 7]) != 0;
}
