// Rates an item against the active filter and returns a mask of what passed: 1 level in range, 2 band at or above
// the limit, 4 bit 6 matches, 0x40 quality matches, 0x10 bit 2 matches, 0x20 no owner. With no filter active the
// answer is 0x77; with no item it is 0.

struct Filter_1404CA160
{
    char unk0x000[0x104];
    int nMinLevel;                              // 0x104
    int nMaxLevel;                              // 0x108
    int nBandStep;                              // 0x10C
    unsigned char nBit6;                        // 0x110
    unsigned char nQuality;                     // 0x111
    unsigned char nBit2;                        // 0x112
};

struct Item_1404CA160
{
    int nOwner;                                 // 0x000
    char unk0x004[0x11D];
    unsigned char nLevel;                       // 0x121
    unsigned short nCode;                       // 0x122
    unsigned char nQuality;                     // 0x124
};

char* sub_0000000140C062C0();   // 0x0000000140C062C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct OptionalFilter_1404CA160
{
    Filter_1404CA160 tValue;                    // 0x000
    char unk0x114[0x120 - 0x114];
    bool bHasValue;                             // 0x120
};

inline Filter_1404CA160* GetFilter_1404CA160()
{
    OptionalFilter_1404CA160* pHolder = reinterpret_cast<OptionalFilter_1404CA160*>(sub_0000000140C062C0() + 0x5162F0);
    return pHolder->bHasValue ? &pHolder->tValue : nullptr;
}

inline bool TryGet(Filter_1404CA160*& p)
{
    OptionalFilter_1404CA160* pHolder = reinterpret_cast<OptionalFilter_1404CA160*>(sub_0000000140C062C0() + 0x5162F0);
    const bool b = pHolder->bHasValue;
    p = b ? &pHolder->tValue : nullptr;
    return b;
}

// 0x00000001404CA160
unsigned int sub_00000001404CA160(Item_1404CA160* pItem)
{
    unsigned int nFlags = 0;
    if (pItem)
    {
        Filter_1404CA160* pFilter;
        if (TryGet(pFilter))
        {
            int nLevel = pItem->nLevel;
            if (nLevel <= pFilter->nMaxLevel && nLevel >= pFilter->nMinLevel)
                nFlags = 1;
            unsigned short nCode = pItem->nCode;
            unsigned char nQuality = pItem->nQuality;
            if ((int)((nCode >> 8) & 0x1F) >= ((nQuality != 1) + 4) * pFilter->nBandStep)
                nFlags |= 2;
            if (((static_cast<unsigned char>(nCode) >> 6) & 1) == pFilter->nBit6)
                nFlags |= 4;
            if (nQuality == pFilter->nQuality)
                nFlags |= 0x40;
            if (((static_cast<unsigned char>(nCode) >> 2) & 1) == pFilter->nBit2)
                nFlags |= 0x10;
            if (pItem->nOwner == 0)
                nFlags |= 0x20;
        }
        else
            nFlags = 0x77;
    }
    return nFlags;
}
