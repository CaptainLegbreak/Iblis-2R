// 0x0000000140865FE0  lane 2r-djd1
// Finds the first entry of a sorted global table whose 64-bit key is not below the given key (lower bound).
struct Entry_140865FE0
{
    unsigned long long nKey;     // +0x00
    char pad08[0x70 - 0x8];
};

struct Table_140865FE0
{
    Entry_140865FE0* pEntries;   // +0x00
    unsigned long long nCount;   // +0x08
};

extern Table_140865FE0 g_0000000141D5F7B0;   // 0x0000000141D5F7B0

// 0x0000000140865FE0
Entry_140865FE0* sub_0000000140865FE0(void* pThis, const unsigned long long* pKey)
{
    Entry_140865FE0* pFirst = g_0000000141D5F7B0.pEntries;
    Entry_140865FE0* pLast = pFirst + g_0000000141D5F7B0.nCount;
    while (pFirst != pLast)
    {
        Entry_140865FE0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
