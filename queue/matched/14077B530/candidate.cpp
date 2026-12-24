#include "D2R/Allocator.h"
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

struct Object_14077B530
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x08];                     // 0x18
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the member at +0x18,
// then frees the object when asked to.
// 0x000000014077B530
Object_14077B530* sub_000000014077B530(Object_14077B530* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pObject->tMember);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
