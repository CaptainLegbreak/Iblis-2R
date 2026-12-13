// 0x00000001408D74E0  lane 2r-djd1
// Finds the first entry of a sorted global table whose 64-bit key is not below the given key (lower bound).
struct Entry_1408D74E0
{
    unsigned long long nKey;     // +0x00
    char pad08[0x70 - 0x8];
};

struct Table_1408D74E0
{
    Entry_1408D74E0* pEntries;   // +0x00
    unsigned long long nCount;   // +0x08
};

extern Table_1408D74E0 g_0000000141E4EA60;   // 0x0000000141E4EA60

// 0x00000001408D74E0
Entry_1408D74E0* sub_00000001408D74E0(void* pThis, const unsigned long long* pKey)
{
    Entry_1408D74E0* pFirst = g_0000000141E4EA60.pEntries;
    Entry_1408D74E0* pLast = pFirst + g_0000000141E4EA60.nCount;
    while (pFirst != pLast)
    {
        Entry_1408D74E0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
