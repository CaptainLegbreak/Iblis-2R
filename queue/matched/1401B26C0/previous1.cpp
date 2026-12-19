// Move assignment: takes the source's shared pointer (leaving it empty), drops the reference this one held, then copies the 0x18-byte payload.

extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1401B1C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Payload_1401B26C0
{
    void* pFirst;                   // 0x00
    void* pSecond;                  // 0x08
    double dThird;                  // 0x10
};

struct SharedPtr_1401B26C0
{
    void* pObject;                  // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    SharedPtr_1401B26C0(SharedPtr_1401B26C0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }

    void Swap(SharedPtr_1401B26C0& tOther)
    {
        void* pTempObject = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTempObject;
        RefCount_1401B1C30* pTempRep = pRep;
        pRep = tOther.pRep;
        tOther.pRep = pTempRep;
    }

    ~SharedPtr_1401B26C0()
    {
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                pRep->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

struct Element_1401B26C0
{
    SharedPtr_1401B26C0 tPtr;       // 0x00
    Payload_1401B26C0 tPayload;     // 0x10
};

// 0x00000001401B26C0
Element_1401B26C0* sub_00000001401B26C0(Element_1401B26C0* pThis, Element_1401B26C0* pOther)
{
    {
        SharedPtr_1401B26C0 tTemp(static_cast<SharedPtr_1401B26C0&&>(pOther->tPtr));
        tTemp.Swap(pThis->tPtr);
    }
    pThis->tPayload = pOther->tPayload;
    return pThis;
}
