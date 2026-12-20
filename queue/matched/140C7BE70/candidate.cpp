#include "D2R/Allocator.h"
struct Optional_140C0ADD0;

extern const char g_0000000141792810[];   // 0x0000000141792810
void sub_0000000140C0ADD0(Optional_140C0ADD0* pOptional);   // 0x0000000140C0ADD0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140C7BE70
void* sub_0000000140C7BE70(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141792810;
    sub_0000000140C0ADD0(reinterpret_cast<Optional_140C0ADD0*>(reinterpret_cast<char*>(pObject) + 0x8));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
