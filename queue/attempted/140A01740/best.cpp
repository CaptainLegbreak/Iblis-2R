struct Item_140A01740
{
    int nIn;                                // +0x0
    int nOut;                               // +0x4
    int nOutAligned;                        // +0x8
};

// One 0xCC-byte entry: a count, up to 16 items and the 16.16 scale they are converted with.
struct Entry_140A01740
{
    int nCount;                             // 0x00
    Item_140A01740 aItems[16];              // 0x04
    int nScale;                             // 0xC4
    int nPadC8;                             // 0xC8
};

struct Table_140A01740
{
    char pad0[8];
    Entry_140A01740 aEntries[1];            // 0x08
};

// x * scale in 16.16 fixed point, rounded half away from zero.
inline int ScaleRound(int nValue, long long nScale)
{
    long long n = (long long)nValue * nScale;
    return (int)((n - (n < 0) + 0x8000) >> 16);
}

inline int Abs(int n) { return n < 0 ? -n : n; }

// Scales an entry's items; every item after the first snaps to the first one's value unless it differs by 128 or
// more. Each result is also stored rounded to a multiple of 64.
// 0x0000000140A01740
void sub_0000000140A01740(Table_140A01740* pTable, unsigned int nIndex)
{
    Entry_140A01740* pEntry = &pTable->aEntries[nIndex];
    int n = pEntry->nCount;
    if (!n)
        return;
    long long nScale = pEntry->nScale;
    Item_140A01740* pItem = &pEntry->aItems[0];
    int* pBase = &pItem->nOut;
    int nValue = ScaleRound(pItem->nIn, nScale);
    *pBase = nValue;
    pItem->nOutAligned = (nValue + 0x20) & ~0x3F;
    ++pItem;
    while (--n)
    {
        int nOut = *pBase;
        int nScaled = ScaleRound(pItem->nIn, nScale);
        int nDiff = nScaled - nOut;
        int nAbs = nDiff >= 0 ? nDiff : nOut - nScaled;
        if (nAbs >= 0x80)
            nOut = nScaled;
        pItem->nOut = nOut;
        pItem->nOutAligned = (nOut + 0x20) & ~0x3F;
        ++pItem;
    }
}
