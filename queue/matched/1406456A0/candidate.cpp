#include "D2R/Allocator.h"
// Scalar deleting destructor: releases the owned object at +0x08 if any, then frees through the default allocator when bit 0 is set.

struct Owned_1406456A0;

struct Owner_1406456A0
{
    void* pUnk00;
    Owned_1406456A0* pOwned;                    // 0x08
};

void sub_00000001406435A0(Owned_1406456A0* pOwned);   // 0x00000001406435A0
// iblis: differs takes the owned object to release; the other units declare it bare because their call needs no argument or casts one in

// 0x00000001406456A0
Owner_1406456A0* sub_00000001406456A0(Owner_1406456A0* pObject, unsigned int nFlags)
{
    if (pObject->pOwned)
        sub_00000001406435A0(pObject->pOwned);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
