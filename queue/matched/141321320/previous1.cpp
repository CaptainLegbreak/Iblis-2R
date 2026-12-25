extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_0000000141321320
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000141321320(RefCount_0000000141321320* pRep)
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
extern void* g_0000000141716808[];   // 0x0000000141716808

struct Callable_0000000141321320
{
    void** volatile pVtbl;
    void* pObject;
    RefCount_0000000141321320* pRep;
    long long nField_1;
    long long nField_2;
};

// 0x0000000141321320
Callable_0000000141321320* sub_0000000141321320(const Callable_0000000141321320* pThis, Callable_0000000141321320* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pObject = pThis->pObject;
    RefCount_0000000141321320* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_0000000141321320(pRep))
        pWhere->pObject = 0;
    pWhere->nField_1 = pThis->nField_1;
    pWhere->nField_2 = pThis->nField_2;
    pWhere->pVtbl = g_0000000141716808;
    return pWhere;
}
