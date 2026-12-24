#include "D2R/Allocator.h"

// 0x00000001405462D0
void operator delete(void* pMemory) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
