// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_000000014132B910
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_000000014132B910(RefCount_000000014132B910* pRep)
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
extern void* g_00000001417F8118[];   // 0x00000001417F8118

struct Callable_000000014132B910
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
    RefCount_000000014132B910* pRep_18;
};

// 0x000000014132B910
Callable_000000014132B910* sub_000000014132B910(const Callable_000000014132B910* pThis, Callable_000000014132B910* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    RefCount_000000014132B910* pRep = pThis->pRep_18;
    pWhere->pRep_18 = pRep;
    if (pRep && !IncrementIfNonZero_000000014132B910(pRep))
        pWhere->pField_10 = 0;
    pWhere->pVtbl = g_00000001417F8118;
    return pWhere;
}
