// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_0000000141295310
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000141295310(RefCount_0000000141295310* pRep)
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
extern void* g_0000000141709AB8[];   // 0x0000000141709AB8

struct Callable_0000000141295310
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_0000000141295310* pRep_10;
};

// 0x0000000141295310
Callable_0000000141295310* sub_0000000141295310(const Callable_0000000141295310* pThis, Callable_0000000141295310* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_0000000141295310* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep && !IncrementIfNonZero_0000000141295310(pRep))
        pWhere->pField_8 = 0;
    pWhere->pVtbl = g_0000000141709AB8;
    return pWhere;
}
