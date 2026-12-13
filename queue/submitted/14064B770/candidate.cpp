// Constructs the entry: locks the given weak reference into a strong one (empty if it expired), and starts with an empty inline name and cleared counters.

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_14064B770
{
    void** pVtbl;
    volatile long nUses;                        // 0x08
    long nWeaks;                                // 0x0C
};

inline bool IncrementIfNonZero_14064B770(RefCount_14064B770* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct WeakRef_14064B770
{
    void* pObject;                              // 0x00
    RefCount_14064B770* pRep;                   // 0x08
};

struct Entry_14064B770
{
    void* pObject;                              // 0x00
    RefCount_14064B770* pRep;                   // 0x08
    char* pName;                                // 0x10
    unsigned long long nNameSize;               // 0x18
    unsigned long long nNameCapacity;           // 0x20
    char szName[0xA0];                          // 0x28
    short nShort;                               // 0xC8
    int nValue;                                 // 0xCC
};

// 0x000000014064B770
Entry_14064B770* sub_000000014064B770(Entry_14064B770* pEntry, const WeakRef_14064B770* pWeak)
{
    pEntry->pObject = pWeak->pObject;
    RefCount_14064B770* pRep = pWeak->pRep;
    pEntry->pRep = pRep;
    if (pRep && !IncrementIfNonZero_14064B770(pRep))
        pEntry->pObject = 0;
    pEntry->nNameSize = 0;
    pEntry->pName = pEntry->szName;
    pEntry->pName[0] = '\0';
    pEntry->nNameCapacity = 0x800000000000009Aull;
    pEntry->nShort = 0;
    pEntry->nValue = 0;
    return pEntry;
}
