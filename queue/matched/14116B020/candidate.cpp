extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

#include "D2R/Allocator.h"

// The control block of a shared reference.
struct RefCount_14116B020
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();      // 0x10
    virtual void Destroy();      // 0x18
    volatile long nUses;         // 0x08
    volatile long nWeaks;        // 0x0C
};

struct Object_14116B020
{
    char aUnknown00[0x10];
    void* pShared;                   // 0x10
    char pad18[0x20];
    RefCount_14116B020* pRefCount;   // 0x38
};

// Scalar deleting destructor: drops the shared reference at 0x10 and frees the object when asked.
// 0x000000014116B020
Object_14116B020* sub_000000014116B020(Object_14116B020* pObject, unsigned int nFlags)
{
    RefCount_14116B020* pRef = pObject->pRefCount;
    if (pRef)
    {
        if (_InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
        {
            pRef->Dispose();
            long n = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
            if (n - 1 == 0)
                pRef->Destroy();
        }
    }
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
