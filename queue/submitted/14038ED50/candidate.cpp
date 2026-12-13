#include "D2Assert.h"

struct Unit_14038ED50
{
    char unk0x00[0x14];
    char nType;                             // 0x14
    char unk0x15[0x2F0 - 0x15];
    int nIndex;                             // 0x2F0
};

struct BitArray_14038ED50
{
    unsigned char* pBits;
};

// True for message 0x203 on a type-1 unit whose bit (index * 16) is not set in the array.
// 0x000000014038ED50
bool sub_000000014038ED50(Unit_14038ED50* pUnit, short nMessage, void* pUnused, BitArray_14038ED50* pBitArray)
{
    if (nMessage != 0x203 || pUnit->nType != 1)
        return false;
    int nIndex = pUnit->nIndex;
    D2_ASSERT(pBitArray);
    int nBit = nIndex << 4;
    if (pBitArray->pBits[nBit >> 3] & (1 << (nBit & 7)))
        return false;
    return true;
}
