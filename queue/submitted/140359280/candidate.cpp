extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_0000000140359280
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000140359280(RefCount_0000000140359280* pRep)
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
extern void* g_0000000141732530[];   // 0x0000000141732530

struct Callable_0000000140359280
{
    void** volatile pVtbl;
    int nField_0;
    void* pObject;
    RefCount_0000000140359280* pRep;
    long long nField_2;
    struct { long long n[2]; } tField_3;
    int nField_4;
    char nField_5;
    long long nField_6;
};

// 0x0000000140359280
Callable_0000000140359280* sub_0000000140359280(const Callable_0000000140359280* pThis, Callable_0000000140359280* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_0 = pThis->nField_0;
    pWhere->pObject = pThis->pObject;
    RefCount_0000000140359280* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_0000000140359280(pRep))
        pWhere->pObject = 0;
    pWhere->nField_2 = pThis->nField_2;
    pWhere->tField_3 = pThis->tField_3;
    pWhere->nField_4 = pThis->nField_4;
    pWhere->nField_5 = pThis->nField_5;
    pWhere->nField_6 = pThis->nField_6;
    pWhere->pVtbl = g_0000000141732530;
    return pWhere;
}
