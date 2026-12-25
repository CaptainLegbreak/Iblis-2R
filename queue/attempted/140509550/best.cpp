
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14050F0B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Quad_14050F0B0
{
    int a[4];
};

struct Entry_14050F0B0
{
    void* p00;                              // 0x00
    void* pObject;                          // 0x08
    RefCount_14050F0B0* pRep;               // 0x10, weak reference
    double f18;                             // 0x18
    int n20;                                // 0x20
    Quad_14050F0B0 t24;                     // 0x24

    __forceinline Entry_14050F0B0(Entry_14050F0B0&& tOther)
        : p00(tOther.p00), pObject(tOther.pObject), pRep(tOther.pRep), f18(tOther.f18), n20(tOther.n20), t24(tOther.t24)
    {
        tOther.pRep = nullptr;
    }
    __forceinline ~Entry_14050F0B0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
    Entry_14050F0B0& sub_000000014050F0B0(Entry_14050F0B0&& tOther);   // 0x000000014050F0B0
    __forceinline Entry_14050F0B0& operator=(Entry_14050F0B0&& tOther)
    {
        RefCount_14050F0B0* pNewRep = tOther.pRep;
        void* pNewObject = tOther.pObject;
        p00 = tOther.p00;
        tOther.pRep = nullptr;
        pObject = pNewObject;
        RefCount_14050F0B0* pOld = pRep;
        pRep = pNewRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
        f18 = tOther.f18;
        n20 = tOther.n20;
        t24 = tOther.t24;
        return *this;
    }
};

struct Pool_140509550
{
    char aUnknown00[0x38];
    Entry_14050F0B0* pEntries;              // 0x38
};

// Swaps two entries of the pool.
// 0x0000000140509550
void sub_0000000140509550(Pool_140509550* pPool, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_14050F0B0* pFirst = &pPool->pEntries[nFirst];
    Entry_14050F0B0* pSecond = &pPool->pEntries[nSecond];
    Entry_14050F0B0 tTemp(static_cast<Entry_14050F0B0&&>(*pFirst));
    pFirst->sub_000000014050F0B0(static_cast<Entry_14050F0B0&&>(*pSecond));
    *pSecond = static_cast<Entry_14050F0B0&&>(tTemp);
}
