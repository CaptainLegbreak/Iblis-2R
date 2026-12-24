#include "D2R/Allocator.h"
#include <intrin.h>

struct RefCount_140CD3890
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern const char g_00000001416B2850[];   // 0x00000001416B2850

struct Object_140CD3890
{
    const void* pVtbl;                      // 0x00
    void* pObject;                          // 0x08
    RefCount_140CD3890* pRep;               // 0x10, weak reference
};

// Scalar deleting destructor: sets the vtable, drops the weak reference, then frees the object through the shared
// allocator when bit 0 of the flags is set.
// 0x0000000140CD3890
Object_140CD3890* sub_0000000140CD3890(Object_140CD3890* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416B2850;
    RefCount_140CD3890* pRep = pObject->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
