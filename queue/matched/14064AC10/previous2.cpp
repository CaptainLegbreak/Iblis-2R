#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
};
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

// Scalar deleting destructor (compiler-made in the original): sets the vtable, then frees when bit 0 is set.
// 0x000000014064AC10
Object* sub_000000014064AC10(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014173CBA8;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
