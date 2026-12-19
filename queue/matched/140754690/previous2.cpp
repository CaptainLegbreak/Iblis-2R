#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
extern const char g_00000001417511C0[];   // 0x00000001417511C0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x0000000140754690
Object* sub_0000000140754690(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417511C0;
    sub_0000000140A7CCF0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
