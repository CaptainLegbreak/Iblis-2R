#include "D2R/Allocator.h"
extern const char g_00000001415E7ED0[];   // 0x00000001415E7ED0
void sub_000000014157AA04(void* p0);   // 0x000000014157AA04
// iblis: differs the callee frees its argument (rcx holds the buffer); the void() declaration elsewhere drops it
extern void* g_00000001415E5B60[];   // 0x00000001415E5B60

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001407C4180
void* sub_00000001407C4180(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001415E7ED0;
    sub_000000014157AA04(*reinterpret_cast<void**>(reinterpret_cast<char*>(pObject) + 0x18));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = (const char*)g_00000001415E5B60;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
