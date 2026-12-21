#include "D2Assert.h"
extern int g_dwBitMasks[];   // 0x000000014165ABB0
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct Owner_140408EB0
{
    char aUnk000[0x11];
    char bEnabled;                          // 0x11
    char aUnk012[0x2];
    char nMode;                             // 0x14
    char aUnk015[0x2F0 - 0x15];
    int nIndex;                             // 0x2F0
};

// 0x0000000140408EB0
bool sub_0000000140408EB0(Owner_140408EB0* pOwner, unsigned short nId, void* pUnused, D2BitBufferStrc* pBits)
{
    if (nId != 0xB0)
        return false;
    int nIndex = pOwner->nIndex;
    D2_ASSERT(pBits);
    unsigned char* pBuffer = pBits->pBuffer;
    long long nBit = nIndex << 4;
    if (pBuffer[nBit >> 3] & (1 << (nBit & 7)))
        return false;
    if (pOwner->bEnabled && pOwner->nMode == 1 && !(pBuffer[(nBit + 15) >> 3] & (1 << ((nBit + 15) & 7))))
        return true;
    ++nBit;
    if (!(pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]))
        return false;
    return true;
}
