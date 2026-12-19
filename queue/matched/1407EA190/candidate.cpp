#include "D2R/Allocator.h"
extern const char g_0000000141755E90[];   // 0x0000000141755E90
void sub_00000001407EA200(void* p0);   // 0x00000001407EA200
extern const char g_00000001417320E0[];   // 0x00000001417320E0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001407EA190
void* sub_00000001407EA190(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141755E90;
    sub_00000001407EA200(reinterpret_cast<char*>(pObject) + 0x40);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417320E0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
