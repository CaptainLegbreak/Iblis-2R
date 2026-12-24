// std::remove_if over (owner, entity) pairs: a pair goes when its owner is not in the list or is flagged there, and
// its entity is destroyed in the registry on the way (components removed, slot put on the free list).
struct Registry_1404CD6B0
{
    char pad0[0x30];
    unsigned int* pSlots;                   // 0x30
    char pad38[0x60 - 0x38];
    unsigned int nFree;                     // 0x60
};

void sub_00000001404C5100(void* pPool, int nHandle);   // 0x00000001404C5100
// iblis: differs the same function, seen through the types this unit names

struct Owner_1404CD6B0
{
    char pad0[0x1B8];
    unsigned long long nId;                 // 0x1B8
};

struct Entry_1404CD6B0
{
    Owner_1404CD6B0* pOwner;                // 0x00
    bool bRemoved;                          // 0x08
};

struct List_1404CD6B0
{
    Entry_1404CD6B0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08

    Entry_1404CD6B0* begin() const { return pData; }
    Entry_1404CD6B0* end() const { return pData + nCount; }
};

struct Pair_1404CD6B0
{
    unsigned long long nId;                 // 0x00
    unsigned int nEntity;                   // 0x08
};

template <class F>
inline Entry_1404CD6B0* FindIf(Entry_1404CD6B0* pFirst, Entry_1404CD6B0* pLast, F tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    return pFirst;
}

struct Pred_1404CD6B0
{
    List_1404CD6B0* pList;                  // 0x00
    void* pUnused08;                        // 0x08
    Registry_1404CD6B0* pRegistry;          // 0x10

    bool operator()(const Pair_1404CD6B0& rPair) const
    {
        Entry_1404CD6B0* pEntry = FindIf(pList->begin(), pList->end(), [tPair = rPair](const Entry_1404CD6B0& tEntry) { return tEntry.pOwner->nId == tPair.nId; });
        if (pEntry != pList->end() && pEntry->bRemoved != 1)
            return false;

        Registry_1404CD6B0* pPool = pRegistry;
        const unsigned int nHandle = rPair.nEntity;
        sub_00000001404C5100(pPool, nHandle);
        const unsigned int nIndex = nHandle & 0xFFFFF;
        pPool->pSlots[nIndex] = ((nHandle & 0xFFF00000) + 0x100000) | pPool->nFree;
        pPool->nFree = nIndex;
        return true;
    }
};

// 0x00000001404CD6B0
Pair_1404CD6B0* sub_00000001404CD6B0(Pair_1404CD6B0* pFirst, Pair_1404CD6B0* pLast, Pred_1404CD6B0& tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    if (pFirst != pLast)
    {
        for (Pair_1404CD6B0* pNext = pFirst; ++pNext != pLast;)
        {
            if (!tPred(*pNext))
            {
                *pFirst = *pNext;
                ++pFirst;
            }
        }
    }
    return pFirst;
}
