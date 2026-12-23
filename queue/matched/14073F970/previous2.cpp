#include "D2R/Allocator.h"
struct sub_000000014073F6D0_Object;
sub_000000014073F6D0_Object* sub_000000014073F6D0(void* pMemory);   // 0x000000014073F6D0

// 0x000000014073F970
sub_000000014073F6D0_Object* sub_000000014073F970()
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    if (pMemory)
        return sub_000000014073F6D0(pMemory);
    return nullptr;
}
