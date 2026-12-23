#include <new>

#include "D2R/Allocator.h"
struct sub_000000014075EE00_Object;
struct Object_14075EE00
{
    Object_14075EE00();   // 0x000000014075EE00
};

// 0x000000014075EFA0
sub_000000014075EE00_Object* sub_000000014075EFA0()
{
    void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
    if (pMemory)
        return ((sub_000000014075EE00_Object*)new (pMemory) Object_14075EE00());
    return nullptr;
}
