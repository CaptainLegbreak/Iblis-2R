extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_000000014084C1B0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_000000014084C1B0(RefCount_000000014084C1B0* pRep)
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
extern void* g_0000000141759330[];   // 0x0000000141759330

struct Callable_000000014084C1B0
{
    void** volatile pVtbl;
    void* pObject;
    RefCount_000000014084C1B0* pRep;
    long long nField_1;
    long long nField_2;
    long long nField_3;
    long long nField_4;
};

// 0x000000014084C1B0
Callable_000000014084C1B0* sub_000000014084C1B0(const Callable_000000014084C1B0* pThis, Callable_000000014084C1B0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pObject = pThis->pObject;
    RefCount_000000014084C1B0* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_000000014084C1B0(pRep))
        pWhere->pObject = 0;
    pWhere->nField_1 = pThis->nField_1;
    pWhere->nField_2 = pThis->nField_2;
    pWhere->nField_3 = pThis->nField_3;
    pWhere->nField_4 = pThis->nField_4;
    pWhere->pVtbl = g_0000000141759330;
    return pWhere;
}
