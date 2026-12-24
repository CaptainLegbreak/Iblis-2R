// std::remove_if over (owner, entity) pairs: a pair goes when its owner is not in the list or is flagged there, and
// its entity is destroyed in the registry on the way (components removed, slot put on the free list).
struct Registry_14053BF50
{
    char pad0[0x30];
    unsigned int* pSlots;                   // 0x30
    char pad38[0x60 - 0x38];
    unsigned int nFree;                     // 0x60
};

void sub_00000001405339A0(void* pPool, int nHandle);   // 0x00000001405339A0
// iblis: differs the same function, seen through the types this unit names

struct Owner_14053BF50
{
    char pad0[0x1B8];
    unsigned long long nId;                 // 0x1B8
};

struct Entry_14053BF50
{
    Owner_14053BF50* pOwner;                // 0x00
    bool bRemoved;                          // 0x08
};

struct List_14053BF50
{
    Entry_14053BF50* pData;                 // 0x00
    unsigned long long nCount;              // 0x08

    Entry_14053BF50* begin() const { return pData; }
    Entry_14053BF50* end() const { return pData + nCount; }
};

struct Pair_14053BF50
{
    unsigned long long nId;                 // 0x00
    unsigned int nEntity;                   // 0x08
};

template <class F>
inline Entry_14053BF50* FindIf(Entry_14053BF50* pFirst, Entry_14053BF50* pLast, F tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    return pFirst;
}

struct Pred_14053BF50
{
    List_14053BF50* pList;                  // 0x00
    void* pUnused08;                        // 0x08
    Registry_14053BF50* pRegistry;          // 0x10

    bool operator()(const Pair_14053BF50& rPair) const
    {
        Entry_14053BF50* pEntry = FindIf(pList->begin(), pList->end(), [tPair = rPair](const Entry_14053BF50& tEntry) { return tEntry.pOwner->nId == tPair.nId; });
        if (pEntry != pList->end() && pEntry->bRemoved != 1)
            return false;

        Registry_14053BF50* pPool = pRegistry;
        const unsigned int nHandle = rPair.nEntity;
        sub_00000001405339A0(pPool, nHandle);
        const unsigned int nIndex = nHandle & 0xFFFFF;
        pPool->pSlots[nIndex] = ((nHandle & 0xFFF00000) + 0x100000) | pPool->nFree;
        pPool->nFree = nIndex;
        return true;
    }
};

// 0x000000014053BF50
Pair_14053BF50* sub_000000014053BF50(Pair_14053BF50* pFirst, Pair_14053BF50* pLast, Pred_14053BF50& tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    if (pFirst != pLast)
    {
        for (Pair_14053BF50* pNext = pFirst; ++pNext != pLast;)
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
