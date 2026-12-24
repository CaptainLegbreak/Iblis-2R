#include "D2R/Allocator.h"
struct sub_0000000140A1CD00_Object;
sub_0000000140A1CD00_Object* sub_0000000140A1CD00(void* pMemory);   // 0x0000000140A1CD00

// 0x0000000140A1CFE0
sub_0000000140A1CD00_Object* sub_0000000140A1CFE0()
{
    void* pMemory = GetAllocator()->Allocate(0xD0, 0x10);
    if (pMemory)
        return sub_0000000140A1CD00(pMemory);
    return nullptr;
}
