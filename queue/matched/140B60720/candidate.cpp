struct CacheEntry_140B60720
{
    char pad00[8];
    unsigned long long nKey0;       // 0x08
    unsigned long long nKey1;       // 0x10
    char pad18[8];
    unsigned long long nLastUsed;   // 0x20
    unsigned int nSize;             // 0x28
    char pad2C[1];
    bool bLocked;                   // 0x2D
    bool bEmpty;                    // 0x2E
    char pad2F[0x70 - 0x2F];
};

struct Cache_140B60720
{
    char pad00[8];
    unsigned int nEntries;          // 0x08
    char pad0C[0x20 - 0x0C];
    unsigned long long nClock;      // 0x20
    CacheEntry_140B60720* pEntries; // 0x28
};

// Finds the entry for the key that is big enough (or empty); failing that, picks the least recently used entry other
// than pExclude. Stamps the entry it returns as just used. *pFound tells whether a filled matching entry was found.
// 0x0000000140B60720
CacheEntry_140B60720* sub_0000000140B60720(Cache_140B60720* pCache, unsigned long long nKey0, unsigned long long nKey1, unsigned int nSize, bool* __restrict pFound, CacheEntry_140B60720* pExclude)
{
    CacheEntry_140B60720* pResult = nullptr;
    unsigned long long nOldest = 0;
    *pFound = false;
    for (unsigned int i = 0; i < pCache->nEntries; ++i)
    {
        CacheEntry_140B60720* pEntry = &pCache->pEntries[i];
        if (!pEntry->bLocked && pEntry->nKey0 == nKey0 && pEntry->nKey1 == nKey1 && (pEntry->nSize >= nSize || pEntry->bEmpty))
        {
            pResult = pEntry;
            *pFound = !pEntry->bEmpty;
            break;
        }
        if (!pEntry->bEmpty && pEntry != pExclude)
        {
            unsigned long long nAge = pCache->nClock - pEntry->nLastUsed;
            if (nAge > nOldest || !pResult)
            {
                nOldest = nAge;
                pResult = pEntry;
            }
        }
    }
    if (pResult)
        pResult->nLastUsed = ++pCache->nClock;
    return pResult;
}
