
#include <intrin.h>

class RefCount_140C2B730
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Handle_140C2B730
{
    void* pObject;                      // 0x00
    RefCount_140C2B730* pRefCount;      // 0x08
    bool bActive;                       // 0x10
};

void sub_00000001405DCB20(Handle_140C2B730* pHandle);   // 0x00000001405DCB20

// Shuts the handle down when it holds an object: notifies 0x1405DCB20, clears the handle, then drops its reference.
// 0x0000000140C2B730
void sub_0000000140C2B730(Handle_140C2B730* pHandle)
{
    if (!pHandle->pObject)
        return;
    sub_00000001405DCB20(pHandle);
    RefCount_140C2B730* pRefCount = pHandle->pRefCount;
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
