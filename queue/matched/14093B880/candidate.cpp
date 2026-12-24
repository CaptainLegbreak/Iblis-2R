#include "D2R/Allocator.h"
struct Handle_0000000140F23F80;
void sub_000000014093FBF0(Handle_0000000140F23F80* pHandle);   // 0x000000014093FBF0
extern const char g_0000000141673DC8[];   // 0x0000000141673DC8

struct Object_14093B880
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x08];                     // 0x18
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the member at +0x18,
// then frees the object when asked to.
// 0x000000014093B880
Object_14093B880* sub_000000014093B880(Object_14093B880* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141673DC8;
    sub_000000014093FBF0(reinterpret_cast<Handle_0000000140F23F80*>(pObject->tMember));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
