extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001414EA310
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001414EA310(RefCount_00000001414EA310* pRep)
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
extern void* g_000000014181D708[];   // 0x000000014181D708

struct Callable_00000001414EA310
{
    void** volatile pVtbl;
    long long nField_0;
    void* pObject;
    RefCount_00000001414EA310* pRep;
    char aPad_2[8];
    long long nField_3;
};

// 0x00000001414EA310
Callable_00000001414EA310* sub_00000001414EA310(const Callable_00000001414EA310* pThis, Callable_00000001414EA310* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_0 = pThis->nField_0;
    pWhere->pObject = pThis->pObject;
    RefCount_00000001414EA310* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_00000001414EA310(pRep))
        pWhere->pObject = 0;
    pWhere->nField_3 = pThis->nField_3;
    pWhere->pVtbl = g_000000014181D708;
    return pWhere;
}
