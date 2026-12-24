#include "D2R/Allocator.h"
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_0000000141668D78[];   // 0x0000000141668D78
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Object_140778E30
{
    const void* pVtbl;
    char pad08[0xB8 - 0x08];
    void* pBuffer;                          // 0xB8
};

// Scalar deleting destructor (compiler-made in the original): frees the buffer through the free hook, resets the
// vtable to the base's, then frees the object when bit 0 is set.
// 0x0000000140778E30
Object_140778E30* sub_0000000140778E30(Object_140778E30* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141668D78;
    if (pObject->pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pObject->pBuffer, 0);
        else
            sub_0000000140771F10(pObject->pBuffer, 0);
        pObject->pBuffer = nullptr;
    }
    pObject->pVtbl = g_0000000141645A60;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
