// Locks the weak reference; when the object is still alive and set, asks it (virtual slot 10) and returns the answer,
// releasing the lock. False when the object is gone or unset.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001410EBE00
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Target_1413070D0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09();
    virtual bool Query();   // slot 10
};

// Drops the use taken by the lock, destroying the object (and its count block) on the last ones.
__forceinline void Release_1413070D0(RefCount_00000001410EBE00* pRefCount)
{
    if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}

struct Owner_1413070D0
{
    char _unk0x00[0x18];
    Target_1413070D0* pTarget;                      // 0x18
    RefCount_00000001410EBE00* pRefCount;           // 0x20

    bool QueryTarget();
};

// 0x00000001413070D0
bool Owner_1413070D0::QueryTarget()
{
    RefCount_00000001410EBE00* pCountLocal = pRefCount;
    RefCount_00000001410EBE00*& pCount = pCountLocal;
    if (!pCount)
        return false;
    long nUses;
    do
    {
        nUses = pCount->nUses;
        if (!nUses)
            return false;
    } while (_InterlockedCompareExchange(&pCount->nUses, nUses + 1, nUses) != nUses);
    if (pTarget)
    {
        bool bResult = pTarget->Query();
        Release_1413070D0(pCount);
        return bResult;
    }
    Release_1413070D0(pCount);
    return false;
}
