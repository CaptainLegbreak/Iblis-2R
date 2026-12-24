extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_000000014030DFE0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_000000014030DFE0(RefCount_000000014030DFE0* pRep)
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
extern void* g_0000000141645E00[];   // 0x0000000141645E00

struct Callable_000000014030DFE0
{
    void** volatile pVtbl;
    int nField_0;
    void* pObject;
    RefCount_000000014030DFE0* pRep;
    long long nField_2;
    struct { long long n[2]; } tField_3;
    int nField_4;
    char nField_5;
    long long nField_6;
};

// 0x000000014030DFE0
Callable_000000014030DFE0* sub_000000014030DFE0(const Callable_000000014030DFE0* pThis, Callable_000000014030DFE0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_0 = pThis->nField_0;
    pWhere->pObject = pThis->pObject;
    RefCount_000000014030DFE0* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_000000014030DFE0(pRep))
        pWhere->pObject = 0;
    pWhere->nField_2 = pThis->nField_2;
    pWhere->tField_3 = pThis->tField_3;
    pWhere->nField_4 = pThis->nField_4;
    pWhere->nField_5 = pThis->nField_5;
    pWhere->nField_6 = pThis->nField_6;
    pWhere->pVtbl = g_0000000141645E00;
    return pWhere;
}
