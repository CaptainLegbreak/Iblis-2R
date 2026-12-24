#include "D2R/Allocator.h"
// Scalar deleting destructor of an object holding one counted reference.

extern const char g_00000001416684C0[];   // 0x00000001416684C0

struct RefCounted_140766060
{
    virtual void Destroy(int nFlags);       // slot 0
    char pad08[0x18 - 0x08];
    int nRefs;                              // 0x18
};

struct Object_140766060
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10 - 0x08];
    RefCounted_140766060* pShared;          // 0x10
};

// Scalar deleting destructor: drops the reference on the shared object (destroying it on the last one), then frees
// through the default allocator when bit 0 is set.
// 0x0000000140766060
Object_140766060* sub_0000000140766060(Object_140766060* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416684C0;
    RefCounted_140766060* pShared = pThis->pShared;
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
