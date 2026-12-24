#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
};
extern const char g_00000001417AE888[];   // 0x00000001417AE888

// Scalar deleting destructor (compiler-made in the original): sets the vtable, then frees when bit 0 is set.
// 0x0000000140EE87D0
Object* sub_0000000140EE87D0(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417AE888;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
