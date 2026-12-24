// Move assignment: takes the source's shared pointer (leaving it empty), drops the reference this one held, then copies the 0x18-byte payload.


#include <intrin.h>

struct RefCount_1401742E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Payload_140174D70
{
    void* pFirst;                   // 0x00
    void* pSecond;                  // 0x08
    double dThird;                  // 0x10
};

struct SharedPtr_140174D70
{
    void* pObject;                  // 0x00
    RefCount_1401742E0* pRep;       // 0x08

    SharedPtr_140174D70(SharedPtr_140174D70&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }

    void Swap(SharedPtr_140174D70& tOther)
    {
        void* pTempObject = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTempObject;
        RefCount_1401742E0* pTempRep = pRep;
        pRep = tOther.pRep;
        tOther.pRep = pTempRep;
    }

    ~SharedPtr_140174D70()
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

struct Element_140174D70
{
    SharedPtr_140174D70 tPtr;       // 0x00
    Payload_140174D70 tPayload;     // 0x10
};

// 0x0000000140174D70
Element_140174D70* sub_0000000140174D70(Element_140174D70* pThis, Element_140174D70* pOther)
{
    {
        SharedPtr_140174D70 tTemp(static_cast<SharedPtr_140174D70&&>(pOther->tPtr));
        tTemp.Swap(pThis->tPtr);
    }
    pThis->tPayload = pOther->tPayload;
    return pThis;
}
