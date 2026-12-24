#include "D2R/Allocator.h"
// Scalar deleting destructor: destroys the owned object at +0x8 (if any), then frees through the default allocator
// when bit 0 is set.

struct Owner_140885A50
{
    void* pVtbl;
    void* pOwned;                               // 0x08
};

void Release(void* pOwned);   // 0x00000001408A61F0
// iblis: differs called here with the owned object in rcx; the other unit only forwards to it with no arguments

// 0x0000000140885A50
Owner_140885A50* sub_0000000140885A50(Owner_140885A50* pObject, unsigned int nFlags)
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
