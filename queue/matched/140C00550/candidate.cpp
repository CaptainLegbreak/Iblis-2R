#include "D2R/Allocator.h"
struct Optional_140B90100;

extern const char g_00000001416A4FD0[];   // 0x00000001416A4FD0
void sub_0000000140B90100(Optional_140B90100* pOptional);   // 0x0000000140B90100

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140C00550
void* sub_0000000140C00550(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001416A4FD0;
    sub_0000000140B90100(reinterpret_cast<Optional_140B90100*>(reinterpret_cast<char*>(pObject) + 0x8));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
