// Assigns a strong reference made from a weak one: takes the pointer only if the use count is still non-zero, stores it with the shared count, then drops the reference that was held before.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_1413492F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

inline bool IncrementIfNonZero_1413492F0(RefCount_1413492F0* pRep)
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

struct Ref_1413492F0
{
    void* pObject;                          // 0x00
    RefCount_1413492F0* pRep;               // 0x08
};

// 0x00000001413492F0
Ref_1413492F0* sub_00000001413492F0(Ref_1413492F0* pThis, const Ref_1413492F0* pWeak)
{
    Ref_1413492F0 tNew;
    tNew.pObject = pWeak->pObject;
    tNew.pRep = pWeak->pRep;
    if (tNew.pRep && !IncrementIfNonZero_1413492F0(tNew.pRep))
        tNew.pObject = nullptr;
    void* pOldObject = pThis->pObject;
    pThis->pObject = tNew.pObject;
    tNew.pObject = pOldObject;
    RefCount_1413492F0* pOld = pThis->pRep;
    pThis->pRep = tNew.pRep;
    tNew.pRep = pOld;
    if (tNew.pRep)
    {
        if (_InterlockedDecrement(&tNew.pRep->nUses) == 0)
        {
            tNew.pRep->Destroy();
            if (_InterlockedDecrement((volatile long*)&tNew.pRep->nWeaks) == 0L)
                tNew.pRep->DeleteThis();
        }
    }
    return pThis;
}
