extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001405D09E0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001405D09E0(RefCount_00000001405D09E0* pRep)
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
extern void* g_00000001417393B0[];   // 0x00000001417393B0

struct Callable_00000001405D09E0
{
    void** volatile pVtbl;
    int nField_8;
    char aPad_C[4];
    void* pObject;
    RefCount_00000001405D09E0* pRep;
    int nField_20;
};

// 0x00000001405D09E0
Callable_00000001405D09E0* sub_00000001405D09E0(const Callable_00000001405D09E0* pThis, Callable_00000001405D09E0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pObject = pThis->pObject;
    RefCount_00000001405D09E0* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_00000001405D09E0(pRep))
        pWhere->pObject = 0;
    pWhere->nField_20 = pThis->nField_20;
    pWhere->pVtbl = g_00000001417393B0;
    return pWhere;
}
