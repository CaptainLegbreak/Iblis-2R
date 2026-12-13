extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1413960B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

inline bool IncrementIfNonZero_1413960B0(RefCount_1413960B0* pRep)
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

struct Target_1413960B0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Notify();   // slot 0x48
};

struct Owner_1413960B0
{
    char pad[0x18];
    Target_1413960B0* pTarget;   // 0x18
    RefCount_1413960B0* pRep;   // 0x20
};

// Locks the weak reference to the target; while it is alive, calls the target's slot 0x48, then releases the lock.
// 0x00000001413960B0
void sub_00000001413960B0(Owner_1413960B0* pThis)
{
    RefCount_1413960B0* pRep = pThis->pRep;
    if (pRep && IncrementIfNonZero_1413960B0(pRep))
    {
        Target_1413960B0* pTarget = pThis->pTarget;
        if (pTarget)
            pTarget->Notify();
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
}
