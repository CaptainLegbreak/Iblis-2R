#include "D2R/Allocator.h"
struct sub_0000000140A98FA0_Object;
sub_0000000140A98FA0_Object* sub_0000000140A98FA0(void* pMemory);   // 0x0000000140A98FA0

// 0x0000000140A99190
sub_0000000140A98FA0_Object* sub_0000000140A99190()
{
    void* pMemory = GetAllocator()->Allocate(0xB8, 0x10);
    if (pMemory)
        return sub_0000000140A98FA0(pMemory);
    return nullptr;
}
