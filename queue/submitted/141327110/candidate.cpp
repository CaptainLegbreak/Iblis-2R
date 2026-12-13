extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_0000000141327110
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000141327110(RefCount_0000000141327110* pRep)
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
extern void* g_00000001417F78E8[];   // 0x00000001417F78E8

struct Callable_0000000141327110
{
    void** volatile pVtbl;
    void* pObject;
    RefCount_0000000141327110* pRep;
    long long nField_18;
};

// 0x0000000141327110
Callable_0000000141327110* sub_0000000141327110(const Callable_0000000141327110* pThis, Callable_0000000141327110* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pObject = pThis->pObject;
    RefCount_0000000141327110* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_0000000141327110(pRep))
        pWhere->pObject = 0;
    pWhere->nField_18 = pThis->nField_18;
    pWhere->pVtbl = g_00000001417F78E8;
    return pWhere;
}
