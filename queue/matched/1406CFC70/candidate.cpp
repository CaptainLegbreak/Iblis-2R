#include "D2R/Allocator.h"
struct sub_00000001406CF9D0_Msg;
sub_00000001406CF9D0_Msg* sub_00000001406CF9D0(sub_00000001406CF9D0_Msg* m);   // 0x00000001406CF9D0

// 0x00000001406CFC70
sub_00000001406CF9D0_Msg* sub_00000001406CFC70()
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    if (pMemory)
        return sub_00000001406CF9D0((sub_00000001406CF9D0_Msg*)pMemory);
    return nullptr;
}
