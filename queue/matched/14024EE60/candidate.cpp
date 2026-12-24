struct Slot_14024EE60
{
    char aData[5];
    bool bUsed;                      // +5
};

struct Fallback_14024EE60
{
    char unk0x00[8];
    int nCount;                      // 0x08
    char unk0x0C[4];
    bool aUsed[1];                   // 0x10
};

struct Object_14024EE60
{
    char unk0x00[0x40];
    Slot_14024EE60* pSlots;          // 0x40
    int nPackedCount;                // 0x48, count in the bits above the low byte
    char unk0x4C[0x70 - 0x4C];
    Fallback_14024EE60* pFallback;   // 0x70
};

// Returns the next used slot after nIndex, or nIndex itself when there is none.
// 0x000000014024EE60
int sub_000000014024EE60(Object_14024EE60* pThis, int nIndex)
{
    int i = nIndex + 1;
    if (pThis->pSlots)
    {
        int nCount = pThis->nPackedCount >> 8;
        for (; i < nCount; ++i)
        {
            if (pThis->pSlots[i].bUsed)
                return i;
        }
    }
    else
    {
        Fallback_14024EE60* p = pThis->pFallback;
        for (; i < p->nCount; ++i)
        {
            if (p->aUsed[i])
                return i;
        }
    }
    return nIndex;
}
