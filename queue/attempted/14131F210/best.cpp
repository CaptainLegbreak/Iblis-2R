// Unregisters the object from its registry, then drops the shared reference it holds at +0x08.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14131F210
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};
struct Handle_14131F210
{
    void* pObject;
    RefCount_14131F210* pRefCount;              // 0x08
};

void* sub_000000014131BF80(void* pObject);   // 0x000000014131BF80
void sub_000000014131FE00(void* pRegistry, Handle_14131F210* pHandle);   // 0x000000014131FE00

// 0x000000014131F210
void sub_000000014131F210(Handle_14131F210* pHandle)
{
    sub_000000014131FE00(sub_000000014131BF80(pHandle), pHandle);
    RefCount_14131F210* pRefCount = pHandle->pRefCount;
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
