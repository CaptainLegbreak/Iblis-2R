extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001405F7D10
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001405F7D10(RefCount_00000001405F7D10* pRep)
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
extern void* g_000000014173B0D0[];   // 0x000000014173B0D0

struct Callable_00000001405F7D10
{
    void** volatile pVtbl;
    int nField_8;
    char aPad_C[4];
    void* pObject;
    RefCount_00000001405F7D10* pRep;
    int nField_20;
};

// 0x00000001405F7D10
Callable_00000001405F7D10* sub_00000001405F7D10(const Callable_00000001405F7D10* pThis, Callable_00000001405F7D10* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pObject = pThis->pObject;
    RefCount_00000001405F7D10* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_00000001405F7D10(pRep))
        pWhere->pObject = 0;
    pWhere->nField_20 = pThis->nField_20;
    pWhere->pVtbl = g_000000014173B0D0;
    return pWhere;
}
