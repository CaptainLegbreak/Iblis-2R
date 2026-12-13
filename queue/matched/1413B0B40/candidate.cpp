extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001413B0B40
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001413B0B40(RefCount_00000001413B0B40* pRep)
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
extern void* g_0000000141803740[];   // 0x0000000141803740

struct Callable_00000001413B0B40
{
    void** volatile pVtbl;
    void* pObject;
    RefCount_00000001413B0B40* pRep;
    long long nField_1;
    long long nField_2;
};

// 0x00000001413B0B40
Callable_00000001413B0B40* sub_00000001413B0B40(const Callable_00000001413B0B40* pThis, Callable_00000001413B0B40* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pObject = pThis->pObject;
    RefCount_00000001413B0B40* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_00000001413B0B40(pRep))
        pWhere->pObject = 0;
    pWhere->nField_1 = pThis->nField_1;
    pWhere->nField_2 = pThis->nField_2;
    pWhere->pVtbl = g_0000000141803740;
    return pWhere;
}
