// Drops the shared reference held at +0x40, then continues with the base teardown.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140C20DE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};
struct Object_0000000140C20D20
{
    char aUnk00[0x40];
    void* pObject;                              // 0x40
    RefCount_140C20DE0* pRefCount;              // 0x48
};

void sub_0000000140C20D20(Object_0000000140C20D20* pThis);   // 0x0000000140C20D20

// 0x0000000140C20DE0
void sub_0000000140C20DE0(Object_0000000140C20D20* pOwner)
{
    RefCount_140C20DE0* pRefCount = pOwner->pRefCount;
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
    sub_0000000140C20D20(pOwner);
}
