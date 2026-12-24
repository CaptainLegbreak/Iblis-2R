#include <new>

#include "D2R/Allocator.h"
struct sub_00000001406EF100_Object;
struct Object_1406EF100
{
    Object_1406EF100();   // 0x00000001406EF100
};

// 0x00000001406EF2A0
sub_00000001406EF100_Object* sub_00000001406EF2A0()
{
    void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
    if (pMemory)
        return ((sub_00000001406EF100_Object*)new (pMemory) Object_1406EF100());
    return nullptr;
}
