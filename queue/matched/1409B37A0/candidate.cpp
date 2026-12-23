#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
struct Object_1409B1CF0
{
    ~Object_1409B1CF0();   // 0x00000001409B1CF0
};

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x00000001409B37A0
Object* sub_00000001409B37A0(Object* pObject, unsigned int nFlags)
{
    ((Object_1409B1CF0*)(&pObject->aMembers[0x0]))->~Object_1409B1CF0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
