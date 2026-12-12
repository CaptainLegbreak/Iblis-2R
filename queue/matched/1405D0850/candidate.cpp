// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001405D0850
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001405D0850(RefCount_00000001405D0850* pRep)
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
extern void* g_00000001417398E8[];   // 0x00000001417398E8

struct Callable_00000001405D0850
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
    char aPad_C[4];
    void* pField_10;
    RefCount_00000001405D0850* pRep_18;
};

// 0x00000001405D0850
Callable_00000001405D0850* sub_00000001405D0850(const Callable_00000001405D0850* pThis, Callable_00000001405D0850* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pField_10 = pThis->pField_10;
    RefCount_00000001405D0850* pRep = pThis->pRep_18;
    pWhere->pRep_18 = pRep;
    if (pRep && !IncrementIfNonZero_00000001405D0850(pRep))
        pWhere->pField_10 = 0;
    pWhere->pVtbl = g_00000001417398E8;
    return pWhere;
}
