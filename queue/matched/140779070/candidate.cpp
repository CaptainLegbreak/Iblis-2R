#include "D2R/Allocator.h"
extern const char g_0000000141668D30[];   // 0x0000000141668D30
void sub_00000001407790E0(void* p0);   // 0x00000001407790E0
extern const char g_0000000141645A60[];   // 0x0000000141645A60

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140779070
void* sub_0000000140779070(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141668D30;
    sub_00000001407790E0(reinterpret_cast<char*>(pObject) + 0x40);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141645A60;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
