#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object_140BFDFC0
{
    const void* pVtbl;       // +0x00
    const void* pVtbl2;      // +0x08, second base
};
extern const char g_000000014164B0D0[];   // 0x000000014164B0D0
extern const char g_000000014169E9E8[];   // 0x000000014169E9E8

// Scalar deleting destructor: resets both base vtables, then frees when bit 0 is set.
// 0x0000000140BFDFC0
Object_140BFDFC0* sub_0000000140BFDFC0(Object_140BFDFC0* pObject, unsigned int nFlags)
{
    pObject->pVtbl2 = g_000000014164B0D0;
    pObject->pVtbl = g_000000014169E9E8;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
