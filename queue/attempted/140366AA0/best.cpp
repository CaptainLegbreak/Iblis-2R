#include "D2Assert.h"

extern int g_000000014165ABB0[];   // 0x000000014165ABB0

struct BitArray_140366AA0
{
    unsigned char* pData;                   // 0x00
};

struct Owner_140366AA0
{
    int nType;                              // 0x00
    char pad04[0xF];
    unsigned char nMode;                    // 0x13
    unsigned char nLevel;                   // 0x14
    unsigned char nRequiredLevel;           // 0x15
    char pad16[0x2DA];
    int nSlot;                              // 0x2F0
};

inline int TestBit_140366AA0(const unsigned char* pData, int nBit)
{
    return pData[nBit >> 3] & g_000000014165ABB0[nBit & 7];
}

// Picks the mode to show for the owner's slot from the slot's flags (bits 13 and 14 of its 16): the owner's own mode,
// 4, or 12 (none).
// 0x0000000140366AA0
void sub_0000000140366AA0(Owner_140366AA0* pOwner, unsigned char* pMode, BitArray_140366AA0* pBits)
{
    int nSlot = pOwner->nSlot;
    D2_ASSERT(pBits);
    unsigned char nLevel = pOwner->nLevel;
    const unsigned char* pData = pBits->pData;
    int bLocked = TestBit_140366AA0(pData, nSlot * 16 + 14);
    if (nLevel >= pOwner->nRequiredLevel)
    {
        if (TestBit_140366AA0(pData, nSlot * 16 + 13))
        {
            D2_ASSERT(nSlot < 41);
            goto unlocked;
        }
        if (pOwner->nType == 4)
        {
        unlocked:
            if (bLocked && nLevel != 6)
                *pMode = pOwner->nMode;
            else
                *pMode = 12;
            return;
        }
        if (pOwner->nType == 10)
            *pMode = pOwner->nMode != 4 ? 12 : 4;
        else
            *pMode = 12;
        return;
    }
    if (!bLocked && (pOwner->nType != 4 || pOwner->nMode != 6 || TestBit_140366AA0(pData, nSlot * 16 + 13)))
        *pMode = pOwner->nMode;
    else
        *pMode = 12;
}
