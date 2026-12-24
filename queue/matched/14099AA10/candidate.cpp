typedef signed long FT_Long;
FT_Long sub_0000000140962BD0(FT_Long a_, FT_Long b_, FT_Long c_);   // 0x0000000140962BD0

struct Mode_14099AA10
{
    char pad00[0x78];
    int nMode;                              // 0x78
};
struct Owner_14099AA10
{
    char pad00[0x90];
    Mode_14099AA10* pMode;                  // 0x90
};
struct Pair_14099AA10
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};
struct Totals_14099AA10
{
    char pad00[0x18];
    Pair_14099AA10* pPairs;                 // 0x18
    char pad20[8];
    unsigned char* pFlags;                  // 0x28
};
struct Source_14099AA10
{
    Owner_14099AA10* pOwner;                // 0x000
    char pad008[0x1CE - 0x8];
    short nFirst;                           // 0x1CE
    short nSecond;                          // 0x1D0
    char pad1D2[0x318 - 0x1D2];
    int nScale;                             // 0x318
    char pad31C[0x373 - 0x31C];
    bool bA;                                // 0x373
    bool bB;                                // 0x374
    bool bC;                                // 0x375
};

// Adds the source's two values into the totals' pair for the slot and marks the slot: the first counts in mode 0x23,
// or in mode 0x28 without the first switch; the second counts unless mode 0x28 has all three switches on.
// 0x000000014099AA10
void sub_000000014099AA10(Source_14099AA10* pThis, Totals_14099AA10* pTotals, unsigned short nSlot, int nLevel)
{
    int nFirst = pThis->nFirst;
    if (nFirst)
    {
        int nMode = pThis->pOwner->pMode->nMode;
        if (nMode == 0x28)
        {
            if (pThis->bA)
                goto first_done;
        }
        else if (nMode != 0x23)
            goto first_done;
        {
            int* pTotal = &pTotals->pPairs[nSlot].nFirst;
            *pTotal += sub_0000000140962BD0(nLevel, nFirst, pThis->nScale);
        }
first_done:
        pTotals->pFlags[nSlot] |= 8;
    }
    int nSecond = pThis->nSecond;
    if (nSecond)
    {
        if (pThis->pOwner->pMode->nMode != 0x28 || !pThis->bA || !pThis->bB || !pThis->bC)
        {
            int* pTotal = &pTotals->pPairs[nSlot].nSecond;
            *pTotal += sub_0000000140962BD0(nLevel, nSecond, pThis->nScale);
        }
        pTotals->pFlags[nSlot] |= 0x10;
    }
}
