#include "D2Assert.h"

struct Bits_140281330 { unsigned char* pData; };

extern int g_dwBitMasks[]; // 0x0000000141578EC0

struct D2BitBufferStrc;

// 0x0000000140281330
int sub_0000000140281330(D2BitBufferStrc* pQuestFlags, int nRow, int nColumn)
{
    Bits_140281330* pBits = (Bits_140281330*)pQuestFlags;
    D2_ASSERT(pBits);
    int nBit = nRow * 16 + nColumn;
    return (pBits->pData[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}
