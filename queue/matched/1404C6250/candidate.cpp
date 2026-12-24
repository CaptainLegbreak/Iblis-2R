extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1404C6250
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

struct SharedPtr_1404C6250
{
    void* pObject;                  // 0x00
    RefCount_1404C6250* pRep;       // 0x08

    SharedPtr_1404C6250(SharedPtr_1404C6250&& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }

    ~SharedPtr_1404C6250()
    {
        if (pRep)
            pRep->DecRef();
    }

    void Swap(SharedPtr_1404C6250& tOther)
    {
        void* pTempObject = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTempObject;
        RefCount_1404C6250* pTempRep = pRep;
        pRep = tOther.pRep;
        tOther.pRep = pTempRep;
    }

    SharedPtr_1404C6250& operator=(SharedPtr_1404C6250&& tOther)
    {
        SharedPtr_1404C6250(static_cast<SharedPtr_1404C6250&&>(tOther)).Swap(*this);
        return *this;
    }
};

struct Holder_1404C6250
{
    void* pKey;                     // 0x00
    SharedPtr_1404C6250 tShared;    // 0x08
};

// 0x00000001404C6250
Holder_1404C6250* sub_00000001404C6250(Holder_1404C6250* pThis, Holder_1404C6250* pOther)
{
    pThis->pKey = pOther->pKey;
    pThis->tShared = static_cast<SharedPtr_1404C6250&&>(pOther->tShared);
    return pThis;
}
