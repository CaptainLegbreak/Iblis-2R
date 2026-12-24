#include "D2R/Allocator.h"
struct sub_0000000140A1F270_Object;
sub_0000000140A1F270_Object* sub_0000000140A1F270(void* pMemory);   // 0x0000000140A1F270

// 0x0000000140A1F460
sub_0000000140A1F270_Object* sub_0000000140A1F460()
{
    void* pMemory = GetAllocator()->Allocate(0xB8, 0x10);
    if (pMemory)
        return sub_0000000140A1F270(pMemory);
    return nullptr;
}
