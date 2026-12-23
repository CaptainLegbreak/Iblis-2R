#include "D2R/Allocator.h"
extern const char g_000000014175D4E0[];   // 0x000000014175D4E0
extern const char g_000000014175D6E8[];   // 0x000000014175D6E8
struct Object_14093BDE0;
void sub_000000014093BDE0(Object_14093BDE0* pThis);   // 0x000000014093BDE0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001409321E0
void* sub_00000001409321E0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014175D4E0;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_000000014175D6E8;
    sub_000000014093BDE0((Object_14093BDE0*)pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
