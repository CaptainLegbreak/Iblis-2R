struct Mode_140A0D7A0
{
    char pad00[0x78];
    int nMode;                              // 0x78
};
struct Owner_140A0D7A0
{
    char pad00[0x90];
    Mode_140A0D7A0* pMode;                  // 0x90
};
struct Pair_140A0D7A0
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};
struct Totals_140A0D7A0
{
    char pad00[0x18];
    Pair_140A0D7A0* pPairs;                 // 0x18
    char pad20[8];
    unsigned char* pFlags;                  // 0x28
};
struct Source_140A0D7A0
{
    Owner_140A0D7A0* pOwner;                // 0x000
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

// Adds a value to the first of the totals' pair for the slot, in mode 0x23 or in mode 0x28 without the first switch, and marks
// the slot.
// 0x0000000140A0D7A0
void sub_0000000140A0D7A0(Source_140A0D7A0* pThis, Totals_140A0D7A0* pTotals, unsigned short nSlot, int nValue)
{
    int nMode = pThis->pOwner->pMode->nMode;
    if (nMode == 0x28)
    {
        if (pThis->bA)
            goto done;
    }
    else if (nMode != 0x23)
        goto done;
    pTotals->pPairs[nSlot].nFirst += nValue;
done:
    pTotals->pFlags[nSlot] |= 8;
}
