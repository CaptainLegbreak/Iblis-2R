#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

void sub_0000000140856B60(void* pObject);   // 0x0000000140856B60

// Scalar deleting destructor (compiler-made in the original): destroys, then frees when bit 0 of the flags is set.
// 0x0000000140856C80
void* sub_0000000140856C80(void* pObject, unsigned int nFlags)
{
    sub_0000000140856B60(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
