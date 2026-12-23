// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001404D5F90
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001404D5F90(RefCount_00000001404D5F90* pRep)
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
extern const void* const g_0000000141736458[];   // 0x0000000141736458

struct Callable_00000001404D5F90
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_00000001404D5F90* pRep_10;
};

// 0x00000001404D5F90
Callable_00000001404D5F90* sub_00000001404D5F90(const Callable_00000001404D5F90* pThis, Callable_00000001404D5F90* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_00000001404D5F90* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep && !IncrementIfNonZero_00000001404D5F90(pRep))
        pWhere->pField_8 = 0;
    pWhere->pVtbl = (void**)g_0000000141736458;
    return pWhere;
}
