#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
struct Object_0000000140962420;
void sub_0000000140962420(Object_0000000140962420* pThis);   // 0x0000000140962420

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x0000000140962890
Object* sub_0000000140962890(Object* pObject, unsigned int nFlags)
{
    sub_0000000140962420((Object_0000000140962420*)&pObject->aMembers[0x0]);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
