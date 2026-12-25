extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001412A04F0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001412A04F0(RefCount_00000001412A04F0* pRep)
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
extern void* g_000000014170A4F8[];   // 0x000000014170A4F8

struct Callable_00000001412A04F0
{
    void** volatile pVtbl;
    void* pObject;
    RefCount_00000001412A04F0* pRep;
    long long nField_18;
};

// 0x00000001412A04F0
Callable_00000001412A04F0* sub_00000001412A04F0(const Callable_00000001412A04F0* pThis, Callable_00000001412A04F0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pObject = pThis->pObject;
    RefCount_00000001412A04F0* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_00000001412A04F0(pRep))
        pWhere->pObject = 0;
    pWhere->nField_18 = pThis->nField_18;
    pWhere->pVtbl = g_000000014170A4F8;
    return pWhere;
}
