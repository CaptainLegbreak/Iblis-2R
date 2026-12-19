extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_1408B51B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Handle_1408B51B0
{
    void* pObject;                      // 0x00
    RefCount_1408B51B0* pRefCount;      // 0x08
};

// Drops the handle's reference and returns the handle.
// 0x00000001408B51B0
Handle_1408B51B0* sub_00000001408B51B0(Handle_1408B51B0* pHandle)
{
    RefCount_1408B51B0* pRefCount = pHandle->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
    return pHandle;
}
