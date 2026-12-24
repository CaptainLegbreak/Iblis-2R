#include "D2R/Allocator.h"
// 0x0000000140B3ABF0
void sub_0000000140B3ABF0(void* pUnused, void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
