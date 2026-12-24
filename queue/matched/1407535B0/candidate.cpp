#include "D2R/Allocator.h"
extern const char g_0000000141559ED0[];   // 0x0000000141559ED0
void sub_00000001414E8158(void* p0);   // 0x00000001414E8158
// iblis: differs the callee frees its argument (rcx holds the buffer); the void() declaration elsewhere drops it
extern void* g_0000000141557B60[];   // 0x0000000141557B60

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001407535B0
void* sub_00000001407535B0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141559ED0;
    sub_00000001414E8158(*reinterpret_cast<void**>(reinterpret_cast<char*>(pObject) + 0x18));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = (const char*)g_0000000141557B60;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
