// Locks the weak pointer at +0x18/+0x20 and, when the object is still alive, calls its slot 7 (+0x38); then drops
// the temporary strong reference (destroying the object and the control block when they were the last).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1413961B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                     // 0x10
    virtual void DeleteThis();                  // 0x18
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C

    bool IncrefNz()
    {
        for (;;)
        {
            long nCount = nUses;
            if (nCount == 0)
                return false;
            if (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) == nCount)
                return true;
        }
    }
    void Decwref()
    {
        long nWeaksLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nWeaksLeft - 1 == 0)
            DeleteThis();
    }
    void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            Decwref();
        }
    }
};
struct Target_1413961B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Notify();                      // 0x38
};
struct Owner_1413961B0
{
    char aUnk00[0x18];
    Target_1413961B0* pTarget;                     // 0x18
    RefCount_1413961B0* pRep;                      // 0x20
};

// 0x00000001413961B0
void sub_00000001413961B0(Owner_1413961B0* pOwner)
{
    RefCount_1413961B0* pRep = pOwner->pRep;
    if (!pRep || !pRep->IncrefNz())
        return;
    Target_1413961B0* pTarget = pOwner->pTarget;
    if (pTarget)
        pTarget->Notify();
    pRep->Decref();
}
