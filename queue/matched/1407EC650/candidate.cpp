#include "D2R/Allocator.h"
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_00000001417560E8[];   // 0x00000001417560E8

struct Object_1407EC650
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x08];                     // 0x18
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the member at +0x18,
// then frees the object when asked to.
// 0x00000001407EC650
Object_1407EC650* sub_00000001407EC650(Object_1407EC650* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pObject->tMember);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
