
#include <intrin.h>

class RefCount_140843DB0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Handle_140843DB0
{
    void* pObject;                      // 0x00
    RefCount_140843DB0* pRefCount;      // 0x08
};

// Drops the handle's reference and returns the handle.
// 0x0000000140843DB0
Handle_140843DB0* sub_0000000140843DB0(Handle_140843DB0* pHandle)
{
    RefCount_140843DB0* pRefCount = pHandle->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
    return pHandle;
}
