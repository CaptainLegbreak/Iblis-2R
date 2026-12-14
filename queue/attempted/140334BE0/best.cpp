struct Range_140334BE0
{
    int nMin;
    int nMax;
};

struct Entry_140334BE0
{
    char unk0x000[0x2F1];
    bool bEnabled;                  // 0x2F1
    char unk0x2F2[2];
    int nBase;                      // 0x2F4
    char unk0x2F8[0x28];
    Range_140334BE0 tRange;         // 0x320
    int nOffset;                    // 0x328
};

struct Owner_140334BE0
{
    char unk0x000[0x102];
    unsigned char nDefaultBase;     // 0x102
    char unk0x103[0xCD];
    Entry_140334BE0* pEntries[1];   // 0x1D0
};

// Returns nValue raised to the entry's lower bound and to its offset base clamped into [nMin, nMax]; a missing or
// disabled entry returns nValue unchanged. An unset base (-1) is taken from the owner's default byte.
// 0x0000000140334BE0
int sub_0000000140334BE0(Owner_140334BE0* pOwner, int nIndex, bool bUse, int nValue)
{
    Entry_140334BE0* pEntry = pOwner->pEntries[nIndex];
    if (!pEntry || !bUse || !pEntry->bEnabled)
        return nValue;
    int nBase = pEntry->nBase;
    if (nBase == -1)
    {
        unsigned char nDefault = pOwner->nDefaultBase;
        if (nDefault == 0xFF)
            return nValue;
        nBase = nDefault;
        pEntry->nBase = nDefault;
    }
    Range_140334BE0 tRange = pEntry->tRange;
    int nLow = tRange.nMin;
    int nHigh = tRange.nMax;
    int nFloor = nValue > nLow ? nValue : nLow;
    int nResult = -1;
    if (nBase != -1)
    {
        nResult = pEntry->nOffset + nBase;
        if (nResult < nLow)
            nResult = nLow;
        else if (nResult > nHigh)
            nResult = nHigh;
    }
    return nFloor > nResult ? nFloor : nResult;
}
