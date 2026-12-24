extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_00000001412F5250
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001412F5250(RefCount_00000001412F5250* pRep)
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

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713758[];   // 0x0000000141713758

struct Callable_00000001412F5250
{
    void** volatile pVtbl;
    long long nField_0;
    long long nField_1;
    void* pObject;
    RefCount_00000001412F5250* pRep;
    long long nField_3;
    struct { long long n[2]; } tField_4;
    short nField_5;
};

// 0x00000001412F5250
Callable_00000001412F5250* sub_00000001412F5250(const Callable_00000001412F5250* pThis, Callable_00000001412F5250* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_0 = pThis->nField_0;
    pWhere->nField_1 = pThis->nField_1;
    pWhere->pObject = pThis->pObject;
    RefCount_00000001412F5250* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_00000001412F5250(pRep))
        pWhere->pObject = 0;
    pWhere->nField_3 = pThis->nField_3;
    pWhere->tField_4 = pThis->tField_4;
    pWhere->nField_5 = pThis->nField_5;
    pWhere->pVtbl = g_0000000141713758;
    return pWhere;
}
