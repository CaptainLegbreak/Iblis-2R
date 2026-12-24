#include "D2R/Allocator.h"
void* sub_0000000140A259A0(void* pMemory);   // 0x0000000140A259A0

// Allocates a 0x80-byte object from the engine allocator and constructs it.
// 0x0000000140A25BE0
void* sub_0000000140A25BE0()
{
    void* pMemory = GetAllocator()->Allocate(0x80, 0x10);
    if (pMemory)
        return sub_0000000140A259A0(pMemory);
    return nullptr;
}
