#include "D2R/Allocator.h"
struct Object_140D4DD10
{
    char pad000[0x1C0];
    const void* pVtbl1C0;                   // 0x1C0
};
extern const char g_00000001416B9F78[];   // 0x00000001416B9F78

// Scalar deleting destructor (compiler-made in the original): resets the vtable at +0x1C0, then frees when bit 0 is
// set.
// 0x0000000140D4DD10
Object_140D4DD10* sub_0000000140D4DD10(Object_140D4DD10* pObject, unsigned int nFlags)
{
    pObject->pVtbl1C0 = g_00000001416B9F78;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
