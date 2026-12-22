#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
void sub_000000014084F7C0(void* pMember);   // 0x000000014084F7C0

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x0000000140854C70
Object* sub_0000000140854C70(Object* pObject, unsigned int nFlags)
{
    sub_000000014084F7C0(&pObject->aMembers[0x0]);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
