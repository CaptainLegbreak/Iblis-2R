// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_0000000140C2E7A0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000140C2E7A0(RefCount_0000000140C2E7A0* pRep)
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
extern void* g_000000014178E2C0[];   // 0x000000014178E2C0

struct Callable_0000000140C2E7A0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_0000000140C2E7A0* pRep_10;
};

// 0x0000000140C2E7A0
Callable_0000000140C2E7A0* sub_0000000140C2E7A0(const Callable_0000000140C2E7A0* pThis, Callable_0000000140C2E7A0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_0000000140C2E7A0* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep && !IncrementIfNonZero_0000000140C2E7A0(pRep))
        pWhere->pField_8 = 0;
    pWhere->pVtbl = g_000000014178E2C0;
    return pWhere;
}
