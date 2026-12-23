#include <new>

#include "D2R/Allocator.h"
struct sub_000000014075EE00_Object;
struct Object_14075EE00
{
    Object_14075EE00();   // 0x000000014075EE00
};

struct Message_14072F110
{
    char pad00[0x10];
    unsigned int nHasBits;                    // 0x10
    char pad14[0x60 - 0x14];
    sub_000000014075EE00_Object* pChild;      // 0x60
};

// Marks the child field present and creates it on first use.
// 0x000000014072F110
sub_000000014075EE00_Object* sub_000000014072F110(Message_14072F110* pThis)
{
    pThis->nHasBits |= 0x80;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
        pThis->pChild = pMemory ? ((sub_000000014075EE00_Object*)new (pMemory) Object_14075EE00()) : nullptr;
    }
    return pThis->pChild;
}
