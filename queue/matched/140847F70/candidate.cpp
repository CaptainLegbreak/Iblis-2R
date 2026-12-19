#include "D2R/Allocator.h"
// Scalar deleting destructor: destroys the owned object at +0x8 (if any), then frees through the default allocator
// when bit 0 is set.

struct Owner_140847F70
{
    void* pVtbl;
    void* pOwned;                               // 0x08
};

void sub_0000000140950CC0(void* pOwned);   // 0x0000000140950CC0
// iblis: differs called here with the owned object in rcx; the other unit only forwards to it with no arguments

// 0x0000000140847F70
Owner_140847F70* sub_0000000140847F70(Owner_140847F70* pObject, unsigned int nFlags)
{
    if (pObject->pOwned)
        sub_0000000140950CC0(pObject->pOwned);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
