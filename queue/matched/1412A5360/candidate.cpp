// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001412A5360
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001412A5360(RefCount_00000001412A5360* pRep)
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
extern void* g_000000014170AB08[];   // 0x000000014170AB08

struct Callable_00000001412A5360
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
    RefCount_00000001412A5360* pRep_18;
};

// 0x00000001412A5360
Callable_00000001412A5360* sub_00000001412A5360(const Callable_00000001412A5360* pThis, Callable_00000001412A5360* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    RefCount_00000001412A5360* pRep = pThis->pRep_18;
    pWhere->pRep_18 = pRep;
    if (pRep && !IncrementIfNonZero_00000001412A5360(pRep))
        pWhere->pField_10 = 0;
    pWhere->pVtbl = g_000000014170AB08;
    return pWhere;
}
