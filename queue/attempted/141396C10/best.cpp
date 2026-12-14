extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Target_141396C10
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Handle(void* pFirst, void* pSecond);
};
struct RefCount_141396C10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
struct Owner_141396C10
{
    char unk0x00[0x18];
    Target_141396C10* pTarget;              // 0x18
    RefCount_141396C10* pRefCount;          // 0x20
};
struct Forwarder_141396C10
{
    void* pVtbl;                            // 0x00
    Owner_141396C10* pOwner;                // 0x08
};

// Locks the owner's weak reference to its target, forwards the two values to the target's handler when it is still alive, then drops the strong reference it took.
// 0x0000000141396C10
void sub_0000000141396C10(Forwarder_141396C10* pThis, void** ppFirst, void** ppSecond)
{
    Owner_141396C10* pOwner = pThis->pOwner;
    void* pSecond = *ppSecond;
    void* pFirst = *ppFirst;
    RefCount_141396C10* pRefCount = pOwner->pRefCount;
    if (!pRefCount)
        return;
    long nUses;
    do
    {
        nUses = pRefCount->nUses;
        if (!nUses)
            return;
    } while (_InterlockedCompareExchange(&pRefCount->nUses, nUses + 1, nUses) != nUses);
    if (pOwner->pTarget)
        pOwner->pTarget->Handle(pFirst, pSecond);
    if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}
