extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)
extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct RefCount_14064B280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Service_14064B280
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
    virtual void Slot48();
    virtual void Slot50();
};

// A shared pointer held under an exclusive lock.
struct LockedPtr_14064B280
{
    Service_14064B280* pObject;     // 0x00
    RefCount_14064B280* pRep;       // 0x08
    _RTL_SRWLOCK* pLock;            // 0x10
    bool bOwnsLock;                 // 0x18

    ~LockedPtr_14064B280()
    {
        if (bOwnsLock)
            ReleaseSRWLockExclusive(pLock);
        RefCount_14064B280* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

LockedPtr_14064B280* sub_000000014064A880(LockedPtr_14064B280* pResult);   // 0x000000014064A880
extern volatile char g_sub_000000014064AD20_Flag;   // 0x0000000141E28F18

// Once the pending flag is cleared (atomically), calls the locked service's slot 0x50.
// 0x000000014064B280
void sub_000000014064B280()
{
    if (_InterlockedExchange8(&g_sub_000000014064AD20_Flag, 0))
    {
        LockedPtr_14064B280 tLocked;
        sub_000000014064A880(&tLocked)->pObject->Slot50();
    }
}
