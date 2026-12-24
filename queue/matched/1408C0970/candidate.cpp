#include "D2R/Allocator.h"
extern const char g_0000000141670678[];   // 0x0000000141670678
extern const char g_00000001416708A0[];   // 0x00000001416708A0
struct Object_1408CA570;
void sub_00000001408CA570(Object_1408CA570* pThis);   // 0x00000001408CA570

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001408C0970
void* sub_00000001408C0970(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141670678;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_00000001416708A0;
    sub_00000001408CA570((Object_1408CA570*)pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
