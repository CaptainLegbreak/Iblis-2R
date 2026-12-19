#include "D2Assert.h"

extern const int g_dwBitMasks[];   // 0x000000014165ABB0

struct BitBuffer_140CB8730
{
    unsigned char* pBits;                   // 0x00
};

void* sub_0000000140180070();   // 0x0000000140180070
void sub_0000000140147FE0(unsigned char nCommand, unsigned short nId);   // 0x0000000140147FE0

struct Slot_140CB8730
{
    int bDone;                              // 0x00
    int nId;                                // 0x04
    char pad08[0x134];
};

struct Owner_140CB8730
{
    char pad000[0x3A4];
    Slot_140CB8730 aSlots[6];               // 0x3A4
};

// For each of the six slots not yet done that holds an id: sets bit 12 of that id's 16-bit group and sends
// command 0x4C with the id.
// 0x0000000140CB8730
void sub_0000000140CB8730(Owner_140CB8730* pThis)
{
    for (long long i = 0; i < 6; ++i)
    {
        Slot_140CB8730* pSlot = &pThis->aSlots[i];
        if (pSlot->bDone)
            continue;
        int nId = pSlot->nId;
        if (nId)
        {
            BitBuffer_140CB8730* pBuffer = (BitBuffer_140CB8730*)sub_0000000140180070();
            D2_ASSERT(pBuffer);
            unsigned char* pBits = pBuffer->pBits;
            long long nBit = (long long)(nId << 4) + 12;
            pBits[nBit >> 3] |= g_dwBitMasks[nBit & 7];
            sub_0000000140147FE0(0x4C, (unsigned short)pSlot->nId);
        }
    }
}
