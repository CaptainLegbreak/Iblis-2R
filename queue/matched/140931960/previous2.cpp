#include "D2R/Allocator.h"
extern const char g_000000014175DE30[];   // 0x000000014175DE30
extern const char g_000000014175D160[];   // 0x000000014175D160
void sub_0000000140EE3860(void* p0);   // 0x0000000140EE3860
void sub_000000014093A1D0(void* p0);   // 0x000000014093A1D0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140931960
void* sub_0000000140931960(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014175DE30;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_000000014175D160;
    sub_0000000140EE3860(reinterpret_cast<char*>(pObject) + 0x5F0);
    sub_000000014093A1D0(pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
