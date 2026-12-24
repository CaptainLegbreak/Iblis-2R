#include "D2R/Allocator.h"
#include <intrin.h>

struct RefCount_140CDB730
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern const char g_000000014162BF30[];   // 0x000000014162BF30

struct Object_140CDB730
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x18 - 0x08];
    void* pObject;                          // 0x18
    RefCount_140CDB730* pRep;               // 0x20, weak reference
};

// Scalar deleting destructor: drops the weak reference, sets the base vtable, then frees the object through the shared
// allocator when bit 0 of the flags is set.
// 0x0000000140CDB730
Object_140CDB730* sub_0000000140CDB730(Object_140CDB730* pObject, unsigned int nFlags)
{
    RefCount_140CDB730* pRep = pObject->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    pObject->pVtbl = g_000000014162BF30;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
