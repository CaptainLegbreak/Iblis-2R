#include "D2R/Allocator.h"
// Scalar deleting destructor: destroys the owned object at +0x8 (if any), then frees through the default allocator
// when bit 0 is set.

struct Owner_1407CC1A0
{
    void* pVtbl;
    void* pOwned;                               // 0x08
};

void Release(void* pOwned);   // 0x00000001408AD340
// iblis: differs called here with the owned object in rcx; the other unit only forwards to it with no arguments

// 0x00000001407CC1A0
Owner_1407CC1A0* sub_00000001407CC1A0(Owner_1407CC1A0* pObject, unsigned int nFlags)
{
    if (pObject->pOwned)
        Release(pObject->pOwned);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
