// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_000000014131B8C0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_000000014131B8C0(RefCount_000000014131B8C0* pRep)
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

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F7030[];   // 0x00000001417F7030

struct Callable_000000014131B8C0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_000000014131B8C0* pRep_10;
};

// 0x000000014131B8C0
Callable_000000014131B8C0* sub_000000014131B8C0(const Callable_000000014131B8C0* pThis, Callable_000000014131B8C0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_000000014131B8C0* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep && !IncrementIfNonZero_000000014131B8C0(pRep))
        pWhere->pField_8 = 0;
    pWhere->pVtbl = g_00000001417F7030;
    return pWhere;
}
