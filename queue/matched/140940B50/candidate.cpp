#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
struct Object_14093F0A0
{
    ~Object_14093F0A0();   // 0x000000014093F0A0
};

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x0000000140940B50
Object* sub_0000000140940B50(Object* pObject, unsigned int nFlags)
{
    ((Object_14093F0A0*)(&pObject->aMembers[0x0]))->~Object_14093F0A0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
