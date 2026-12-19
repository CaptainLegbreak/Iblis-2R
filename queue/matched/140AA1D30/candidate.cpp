#include "D2R/Allocator.h"
void* sub_0000000140AA1BC0(void* pMemory);   // 0x0000000140AA1BC0

// Allocates a 0x68-byte object from the engine allocator and constructs it.
// 0x0000000140AA1D30
void* sub_0000000140AA1D30()
{
    void* pMemory = GetAllocator()->Allocate(0x68, 0x10);
    if (pMemory)
        return sub_0000000140AA1BC0(pMemory);
    return nullptr;
}
