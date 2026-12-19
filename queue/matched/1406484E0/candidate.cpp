#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
};
extern const char g_000000014173C8C0[];   // 0x000000014173C8C0

// Scalar deleting destructor (compiler-made in the original): sets the vtable, then frees when bit 0 is set.
// 0x00000001406484E0
Object* sub_00000001406484E0(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014173C8C0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
