extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_14027D6D0
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

struct Unit_14027D6D0
{
    char pad00[0x90];
    void* pDefault;                             // 0x90
    void* pObject;                              // 0x98
    RefCount_14027D6D0* pRep;                   // 0xA0
};

inline bool IncrementIfNonZero_14027D6D0(RefCount_14027D6D0* pRep)
{
    long nCount;
    do
    {
        nCount = pRep->nUses;
        if (nCount == 0)
            return false;
    } while (_InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount) != nCount);
    return true;
}

inline void Release_14027D6D0(RefCount_14027D6D0* pRep)
{
    if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

struct Ref_14027D6D0
{
    void* pObject;                              // 0x00
    RefCount_14027D6D0* pRep;                   // 0x08

    ~Ref_14027D6D0()
    {
        if (pRep)
            Release_14027D6D0(pRep);
    }
};

// 0x000000014027D6D0
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit)
{
    Ref_14027D6D0 tRef;
    tRef.pObject = nullptr;
    tRef.pRep = pUnit->pRep;
    if (tRef.pRep)
    {
        if (IncrementIfNonZero_14027D6D0(tRef.pRep))
            tRef.pObject = pUnit->pObject;
        else
            tRef.pRep = nullptr;
    }
    if (tRef.pObject)
        return tRef.pObject;
    return pUnit->pDefault;
}
