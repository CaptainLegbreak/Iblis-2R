// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001412C4460
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001412C4460(RefCount_00000001412C4460* pRep)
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
extern const void* const g_000000014170C848[];   // 0x000000014170C848

struct Callable_00000001412C4460
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_00000001412C4460* pRep_10;
};

// 0x00000001412C4460
Callable_00000001412C4460* sub_00000001412C4460(const Callable_00000001412C4460* pThis, Callable_00000001412C4460* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_00000001412C4460* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep && !IncrementIfNonZero_00000001412C4460(pRep))
        pWhere->pField_8 = 0;
    pWhere->pVtbl = (void**)g_000000014170C848;
    return pWhere;
}
