#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
struct Owner_1407DE680
{
    void Clear();   // 0x00000001407DE680
};

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x00000001407E3AC0
Object* sub_00000001407E3AC0(Object* pObject, unsigned int nFlags)
{
    ((Owner_1407DE680*)(&pObject->aMembers[0x0]))->Clear();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
