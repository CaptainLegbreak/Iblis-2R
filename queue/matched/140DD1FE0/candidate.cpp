#include "D2R/Allocator.h"
struct Object_140DD1FE0
{
    char pad000[0x1C0];
    const void* pVtbl1C0;                   // 0x1C0
};
extern const char g_00000001417A7518[];   // 0x00000001417A7518

// Scalar deleting destructor (compiler-made in the original): resets the vtable at +0x1C0, then frees when bit 0 is
// set.
// 0x0000000140DD1FE0
Object_140DD1FE0* sub_0000000140DD1FE0(Object_140DD1FE0* pObject, unsigned int nFlags)
{
    pObject->pVtbl1C0 = g_00000001417A7518;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
