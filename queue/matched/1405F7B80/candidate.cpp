// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001405F7B80
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001405F7B80(RefCount_00000001405F7B80* pRep)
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
extern void* g_000000014173B100[];   // 0x000000014173B100

struct Callable_00000001405F7B80
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
    char aPad_C[4];
    void* pField_10;
    RefCount_00000001405F7B80* pRep_18;
};

// 0x00000001405F7B80
Callable_00000001405F7B80* sub_00000001405F7B80(const Callable_00000001405F7B80* pThis, Callable_00000001405F7B80* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pField_10 = pThis->pField_10;
    RefCount_00000001405F7B80* pRep = pThis->pRep_18;
    pWhere->pRep_18 = pRep;
    if (pRep && !IncrementIfNonZero_00000001405F7B80(pRep))
        pWhere->pField_10 = 0;
    pWhere->pVtbl = g_000000014173B100;
    return pWhere;
}
