#include "D2R/Allocator.h"
// realloc-style entry on the global allocator: allocates (at least 1 byte) when there is no block, frees it when the
// new size is 0, otherwise resizes it with 0x10 bytes added. The first parameter is unused.
// 0x0000000140B3AB40
void* sub_0000000140B3AB40(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign)
{
    IAllocator* pAllocator = GetAllocator();
    if (!pMemory)
        return pAllocator->Allocate(nSize ? nSize : 1, nAlign);
    if (!nSize)
    {
        pAllocator->Free(pMemory);
        return nullptr;
    }
    return pAllocator->Reallocate(pMemory, nSize + 0x10, nAlign);
}
