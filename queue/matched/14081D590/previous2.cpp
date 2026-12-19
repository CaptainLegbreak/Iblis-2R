#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

void sub_000000014081D7C0(void* pObject);   // 0x000000014081D7C0

// Scalar deleting destructor (compiler-made in the original): destroys, then frees when bit 0 of the flags is set.
// 0x000000014081D590
void* sub_000000014081D590(void* pObject, unsigned int nFlags)
{
    sub_000000014081D7C0(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
