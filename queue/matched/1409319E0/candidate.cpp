#include "D2R/Allocator.h"
extern const char g_000000014175DB08[];   // 0x000000014175DB08
extern const char g_000000014175D450[];   // 0x000000014175D450
void sub_0000000140EE3860(void* p0);   // 0x0000000140EE3860
void sub_000000014093AAD0(void* p0);   // 0x000000014093AAD0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001409319E0
void* sub_00000001409319E0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014175DB08;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_000000014175D450;
    sub_0000000140EE3860(reinterpret_cast<char*>(pObject) + 0x358);
    sub_000000014093AAD0(pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
