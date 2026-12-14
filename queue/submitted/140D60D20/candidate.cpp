// Releases the shared reference whose control block is at +0x18, then the weak reference whose control block is at +0x08.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCountBase_140D60D20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;   // 0x08
    long volatile nWeaks;   // 0x0C
};
struct Object_140D60D20
{
    void* pWeakPtr;                      // 0x00
    RefCountBase_140D60D20* pWeakRep;    // 0x08
    void* pSharedPtr;                    // 0x10
    RefCountBase_140D60D20* pSharedRep;  // 0x18
};

// 0x0000000140D60D20
void sub_0000000140D60D20(Object_140D60D20* pThis)
{
    RefCountBase_140D60D20* pRep = pThis->pSharedRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
    pRep = pThis->pWeakRep;
    if (pRep)
    {
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}
