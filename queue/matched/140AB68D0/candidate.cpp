#include "D2R/Allocator.h"
extern const char g_000000014168A240[];   // 0x000000014168A240
extern const char g_000000014162BF30[];   // 0x000000014162BF30

struct Object_140AB68D0
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];
    void (*pfnRelease)(void* pUser);    // 0x18
    void* pUser;                        // 0x20
};

// Scalar deleting destructor: runs the release callback, drops to the base vtable, then frees through the default allocator.
// 0x0000000140AB68D0
Object_140AB68D0* sub_0000000140AB68D0(Object_140AB68D0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014168A240;
    if (pObject->pfnRelease)
        pObject->pfnRelease(pObject->pUser);
    pObject->pVtbl = g_000000014162BF30;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
