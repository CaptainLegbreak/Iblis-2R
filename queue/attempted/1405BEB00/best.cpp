extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1405BEB00
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1405BEB00(RefCount_1405BEB00* pRep)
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

struct Value_1405BEB00
{
    void* pFirst;
    void* pSecond;
    void* pObject;
    RefCount_1405BEB00* pRep;
    int nValue;
};

// Builds a value by moving the first pair out of the source and locking a strong copy of its weak pointer.
// 0x00000001405BEB00
Value_1405BEB00* sub_00000001405BEB00(Value_1405BEB00* pThis, Value_1405BEB00* pOther)
{
    pThis->pFirst = pOther->pFirst;
    pThis->pSecond = pOther->pSecond;
    pOther->pFirst = nullptr;
    pOther->pSecond = nullptr;
    pThis->pObject = pOther->pObject;
    RefCount_1405BEB00* pRep = pOther->pRep;
    pThis->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1405BEB00(pRep))
        pThis->pObject = nullptr;
    pThis->nValue = pOther->nValue;
    return pThis;
}
