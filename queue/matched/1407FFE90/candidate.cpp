#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

void Object_1407FFEF0(void* pObject);   // 0x00000001407FFEF0

// Scalar deleting destructor (compiler-made in the original): destroys, then frees when bit 0 of the flags is set.
// 0x00000001407FFE90
void* sub_00000001407FFE90(void* pObject, unsigned int nFlags)
{
    Object_1407FFEF0(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
