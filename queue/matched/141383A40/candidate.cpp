extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_0000000141383A40
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000141383A40(RefCount_0000000141383A40* pRep)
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
extern void* g_0000000141800268[];   // 0x0000000141800268

struct Callable_0000000141383A40
{
    void** volatile pVtbl;
    long long nField_0;
    long long nField_1;
    void* pObject;
    RefCount_0000000141383A40* pRep;
    long long nField_3;
    struct { long long n[2]; } tField_4;
    short nField_5;
};

// 0x0000000141383A40
Callable_0000000141383A40* sub_0000000141383A40(const Callable_0000000141383A40* pThis, Callable_0000000141383A40* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_0 = pThis->nField_0;
    pWhere->nField_1 = pThis->nField_1;
    pWhere->pObject = pThis->pObject;
    RefCount_0000000141383A40* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_0000000141383A40(pRep))
        pWhere->pObject = 0;
    pWhere->nField_3 = pThis->nField_3;
    pWhere->tField_4 = pThis->tField_4;
    pWhere->nField_5 = pThis->nField_5;
    pWhere->pVtbl = g_0000000141800268;
    return pWhere;
}
