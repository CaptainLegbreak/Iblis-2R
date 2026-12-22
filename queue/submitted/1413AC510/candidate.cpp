extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Target_1413AC510
{
    virtual void Slot0(); virtual void Slot1();
    virtual void Handle(void* pFirst, void* pSecond);
};
struct RefCount_1413AC510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
struct Owner_1413AC510
{
    char unk0x00[0x80];
    Target_1413AC510* pTarget;              // 0x80
    RefCount_1413AC510* pRefCount;          // 0x88
};
struct Forwarder_1413AC510
{
    void* pVtbl;                            // 0x00
    Owner_1413AC510* pOwner;                // 0x08
};

// Locks the owner's weak reference to its target, forwards the two values to the target's handler when it is still alive, then drops the strong reference it took.
// 0x00000001413AC510
void sub_00000001413AC510(Forwarder_1413AC510* pThis, void** ppFirst, void** ppSecond)
{
    Owner_1413AC510* pOwner = pThis->pOwner;
    void* pSecond = *ppSecond;
    void* pFirst = *ppFirst;
    RefCount_1413AC510* pRefCount = pOwner->pRefCount;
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
