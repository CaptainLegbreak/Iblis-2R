// Locks the weak reference; when the object is still alive and set, asks it (virtual slot 10) and returns the answer,
// releasing the lock. False when the object is gone or unset.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001411702B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Target_141396CB0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09();
    virtual void Slot10();
    virtual bool Query();   // slot 11
};

// Drops the use taken by the lock, destroying the object (and its count block) on the last ones.
__forceinline void Release_141396CB0(RefCount_00000001411702B0* pRefCount)
{
    if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}

struct Owner_141396CB0
{
    char _unk0x00[0x18];
    Target_141396CB0* pTarget;                      // 0x18
    RefCount_00000001411702B0* pRefCount;           // 0x20
};

struct Holder_141396CB0
{
    char _unk0x00[8];
    Owner_141396CB0* pOwner;                        // 0x08

    bool QueryTarget();
};

// 0x0000000141396CB0
bool Holder_141396CB0::QueryTarget()
{
    Owner_141396CB0* pThat = pOwner;
    RefCount_00000001411702B0* pCount = pThat->pRefCount;
    if (!pCount)
        return false;
    long nUses;
    do
    {
        nUses = pCount->nUses;
        if (!nUses)
            return false;
    } while (_InterlockedCompareExchange(&pCount->nUses, nUses + 1, nUses) != nUses);
    if (pThat->pTarget)
    {
        bool bResult = pThat->pTarget->Query();
        Release_141396CB0(pCount);
        return bResult;
    }
    Release_141396CB0(pCount);
    return false;
}
