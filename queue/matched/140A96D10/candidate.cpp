#include "D2R/Allocator.h"
struct sub_0000000140A96A30_Object;
sub_0000000140A96A30_Object* sub_0000000140A96A30(void* pMemory);   // 0x0000000140A96A30

// 0x0000000140A96D10
sub_0000000140A96A30_Object* sub_0000000140A96D10()
{
    void* pMemory = GetAllocator()->Allocate(0xD0, 0x10);
    if (pMemory)
        return sub_0000000140A96A30(pMemory);
    return nullptr;
}
