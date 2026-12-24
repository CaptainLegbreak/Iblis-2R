extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001412A0B60
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001412A0B60(RefCount_00000001412A0B60* pRep)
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
extern void* g_000000014170A300[];   // 0x000000014170A300

struct Callable_00000001412A0B60
{
    void** volatile pVtbl;
    void* pObject;
    RefCount_00000001412A0B60* pRep;
    long long nField_18;
};

// 0x00000001412A0B60
Callable_00000001412A0B60* sub_00000001412A0B60(const Callable_00000001412A0B60* pThis, Callable_00000001412A0B60* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pObject = pThis->pObject;
    RefCount_00000001412A0B60* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_00000001412A0B60(pRep))
        pWhere->pObject = 0;
    pWhere->nField_18 = pThis->nField_18;
    pWhere->pVtbl = g_000000014170A300;
    return pWhere;
}
