#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
};
extern const char g_000000014173F8D0[];   // 0x000000014173F8D0
void EnumType_000000014014D5A0(void* pObject);   // 0x00000001406657F0

// Scalar deleting destructor (compiler-made in the original): sets the vtable, destroys the members or base, then
// frees when bit 0 of the flags is set.
// 0x000000014067E6B0
Object* sub_000000014067E6B0(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014173F8D0;
    EnumType_000000014014D5A0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
