// Resets the shared pointer held at +0x58: clears it, then drops one use and, on the last, one weak reference.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140BF9400
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};
struct Owner_140BF9400
{
    char aUnk00[0x58];
    void* pObject;                              // 0x58
    RefCount_140BF9400* pRefCount;              // 0x60
};

// 0x0000000140BF9400
void sub_0000000140BF9400(Owner_140BF9400* pOwner)
{
    RefCount_140BF9400* pRefCount = pOwner->pRefCount;
    pOwner->pObject = nullptr;
    pOwner->pRefCount = nullptr;
    if (pRefCount)
    {
        if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            pRefCount->Dispose();
            long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->Destroy();
        }
    }
}
