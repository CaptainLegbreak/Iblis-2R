#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

void EnumType_000000014014D5A0(void* pObject);   // 0x00000001406657F0

// Scalar deleting destructor (compiler-made in the original): destroys, then frees when bit 0 of the flags is set.
// 0x0000000140665790
void* sub_0000000140665790(void* pObject, unsigned int nFlags)
{
    EnumType_000000014014D5A0(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
