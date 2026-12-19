#include "D2R/Allocator.h"
// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
extern const char g_0000000141750B40[];   // 0x0000000141750B40
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x00000001407510D0
Object* sub_00000001407510D0(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141750B40;
    sub_0000000140A7CCF0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
