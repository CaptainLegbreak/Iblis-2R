#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
struct Object140C0F9A0;
void sub_0000000140C0F9A0(Object140C0F9A0* pObject);   // 0x0000000140C0F9A0

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x0000000140C10E50
Object* sub_0000000140C10E50(Object* pObject, unsigned int nFlags)
{
    sub_0000000140C0F9A0((Object140C0F9A0*)&pObject->aMembers[0x0]);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
