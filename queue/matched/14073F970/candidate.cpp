#include "D2R/Allocator.h"
struct sub_000000014073F6D0_Msg;
sub_000000014073F6D0_Msg* sub_000000014073F6D0(sub_000000014073F6D0_Msg* m);   // 0x000000014073F6D0

// 0x000000014073F970
sub_000000014073F6D0_Msg* sub_000000014073F970()
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    if (pMemory)
        return sub_000000014073F6D0((sub_000000014073F6D0_Msg*)pMemory);
    return nullptr;
}
