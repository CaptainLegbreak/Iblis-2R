extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140534AF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    void DecWeak()
    {
        long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }

    void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecWeak();
        }
    }
};

struct SharedPtr_140534AF0
{
    void* pObject;                  // 0x00
    RefCount_140534AF0* pRep;       // 0x08

    SharedPtr_140534AF0(SharedPtr_140534AF0&& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }

    ~SharedPtr_140534AF0()
    {
        if (pRep)
            pRep->DecRef();
    }

    void Swap(SharedPtr_140534AF0& tOther)
    {
        void* pTempObject = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTempObject;
        RefCount_140534AF0* pTempRep = pRep;
        pRep = tOther.pRep;
        tOther.pRep = pTempRep;
    }

    SharedPtr_140534AF0& operator=(SharedPtr_140534AF0&& tOther)
    {
        SharedPtr_140534AF0(static_cast<SharedPtr_140534AF0&&>(tOther)).Swap(*this);
        return *this;
    }
};

struct Holder_140534AF0
{
    void* pKey;                     // 0x00
    SharedPtr_140534AF0 tShared;    // 0x08
};

// 0x0000000140534AF0
Holder_140534AF0* sub_0000000140534AF0(Holder_140534AF0* pThis, Holder_140534AF0* pOther)
{
    pThis->pKey = pOther->pKey;
    pThis->tShared = static_cast<SharedPtr_140534AF0&&>(pOther->tShared);
    return pThis;
}
