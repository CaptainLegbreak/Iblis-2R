#include "D2R/Allocator.h"
// Scalar deleting destructor: releases the owned object at +0x08 if any, then frees through the default allocator when bit 0 is set.

struct Owned_1405D5D30;

struct Owner_1405D5D30
{
    void* pUnk00;
    Owned_1405D5D30* pOwned;                    // 0x08
};

void Release(Owned_1405D5D30* pOwned);   // 0x00000001405D3C30
// iblis: differs takes the owned object to release; the other units declare it bare because their call needs no argument or casts one in

// 0x00000001405D5D30
Owner_1405D5D30* sub_00000001405D5D30(Owner_1405D5D30* pObject, unsigned int nFlags)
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
