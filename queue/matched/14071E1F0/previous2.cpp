#include "D2R/Allocator.h"
struct Owned;
struct Object
{
    const void* pVtbl;
    char aMembers[0x10];
    struct Owned* pOwned;   // 0x18
    struct Owned* pOwnedSecond;   // 0x20
};
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
extern const char g_000000014174A140[];   // 0x000000014174A140
extern Object* g_0000000141DDCD40;   // 0x0000000141DDCD40
// iblis: differs the default instance of this message, compared with the object being destroyed

// Scalar deleting destructor of a generated message: deletes the two owned submessages unless this is the default instance, destroys the
// members, then frees the object when bit 0 of the flags is set.
// 0x000000014071E1F0
Object* sub_000000014071E1F0(Object* pObject, unsigned int nFlags)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pObject != g_0000000141DDCD40)
    {
        pObject->pVtbl = g_000000014174A140;
        if (pObject->pOwned)
            pObject->pOwned->DeletingDestructor(1);
        if (pObject->pOwnedSecond)
            pObject->pOwnedSecond->DeletingDestructor(1);
    }
    else
        pObject->pVtbl = g_000000014174A140;
    sub_0000000140A7CCF0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
