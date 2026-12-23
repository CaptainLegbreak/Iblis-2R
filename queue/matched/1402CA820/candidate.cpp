#include "D2Assert.h"

struct Bits_1402CA820 { unsigned char* pData; };

extern int g_dwBitMasks[]; // 0x000000014165ABB0

struct D2BitBufferStrc;

// 0x00000001402CA820
int sub_00000001402CA820(D2BitBufferStrc* pQuestFlags, int nRow, int nColumn)
{
    Bits_1402CA820* pBits = (Bits_1402CA820*)pQuestFlags;
    D2_ASSERT(pBits);
    int nBit = nRow * 16 + nColumn;
    return (pBits->pData[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}
