extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_000000014145BCE0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_000000014145BCE0(RefCount_000000014145BCE0* pRep)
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

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141730A68[];   // 0x0000000141730A68

struct Callable_000000014145BCE0
{
    void** volatile pVtbl;
    long long nField_0;
    void* pObject;
    RefCount_000000014145BCE0* pRep;
    char aPad_2[8];
    long long nField_3;
};

// 0x000000014145BCE0
Callable_000000014145BCE0* sub_000000014145BCE0(const Callable_000000014145BCE0* pThis, Callable_000000014145BCE0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_0 = pThis->nField_0;
    pWhere->pObject = pThis->pObject;
    RefCount_000000014145BCE0* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_000000014145BCE0(pRep))
        pWhere->pObject = 0;
    pWhere->nField_3 = pThis->nField_3;
    pWhere->pVtbl = g_0000000141730A68;
    return pWhere;
}
