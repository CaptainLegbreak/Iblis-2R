#include "D2R/Allocator.h"
// Scalar deleting destructor of an object holding one counted reference.

extern const char g_00000001417555F0[];   // 0x00000001417555F0

struct RefCounted_1407D7180
{
    virtual void Destroy(int nFlags);       // slot 0
    char pad08[0x18 - 0x08];
    int nRefs;                              // 0x18
};

struct Object_1407D7180
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10 - 0x08];
    RefCounted_1407D7180* pShared;          // 0x10
};

// Scalar deleting destructor: drops the reference on the shared object (destroying it on the last one), then frees
// through the default allocator when bit 0 is set.
// 0x00000001407D7180
Object_1407D7180* sub_00000001407D7180(Object_1407D7180* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417555F0;
    RefCounted_1407D7180* pShared = pThis->pShared;
    if (pShared)
    {
        if (--pShared->nRefs <= 0)
            pShared->Destroy(1);
        pThis->pShared = nullptr;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
