#include "D2R/Allocator.h"
// Scalar deleting destructor: destroys the owned object at +0x8 (if any), then frees through the default allocator
// when bit 0 is set.

struct Owner_14083D360
{
    void* pVtbl;
    void* pOwned;                               // 0x08
};

void sub_000000014091E930(void* pOwned);   // 0x000000014091E930
// iblis: differs called here with the owned object in rcx; the other unit only forwards to it with no arguments

// 0x000000014083D360
Owner_14083D360* sub_000000014083D360(Owner_14083D360* pObject, unsigned int nFlags)
{
    if (pObject->pOwned)
        sub_000000014091E930(pObject->pOwned);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
