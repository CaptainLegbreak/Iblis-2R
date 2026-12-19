#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
};
extern char g_0000000141746898[];   // 0x0000000141746898
void EnumType_000000014014D5A0(void* pObject);   // 0x00000001406657F0

// Scalar deleting destructor (compiler-made in the original): sets the vtable, destroys the members or base, then
// frees when bit 0 of the flags is set.
// 0x00000001406C7120
Object* sub_00000001406C7120(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141746898;
    EnumType_000000014014D5A0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
