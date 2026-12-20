extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_140CA7240
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Handle_140CA7240
{
    void* pObject;                      // 0x00
    RefCount_140CA7240* pRefCount;      // 0x08
    bool bActive;                       // 0x10
};

void sub_000000014064C440(Handle_140CA7240* pHandle);   // 0x000000014064C440

// Shuts the handle down when it holds an object: notifies 0x14064C440, clears the handle, then drops its reference.
// 0x0000000140CA7240
void sub_0000000140CA7240(Handle_140CA7240* pHandle)
{
    if (!pHandle->pObject)
        return;
    sub_000000014064C440(pHandle);
    RefCount_140CA7240* pRefCount = pHandle->pRefCount;
    pHandle->bActive = false;
    pHandle->pObject = nullptr;
    pHandle->pRefCount = nullptr;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}
