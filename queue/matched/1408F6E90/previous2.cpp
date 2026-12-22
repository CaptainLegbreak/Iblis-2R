#include "D2R/Allocator.h"
// Scalar deleting destructor: destroys the owned object at +0x8 (if any), then frees through the default allocator
// when bit 0 is set.

struct Owner_1408F6E90
{
    void* pVtbl;
    void* pOwned;                               // 0x08
};

void sub_0000000140917800(void* pOwned);   // 0x0000000140917800
// iblis: differs called here with the owned object in rcx; the other unit only forwards to it with no arguments

// 0x00000001408F6E90
Owner_1408F6E90* sub_00000001408F6E90(Owner_1408F6E90* pObject, unsigned int nFlags)
{
    if (pObject->pOwned)
        sub_0000000140917800(pObject->pOwned);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
