#include "D2R/Allocator.h"
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
struct SmallArray_00000001407ECC80;
void sub_0000000140F0A650(SmallArray_00000001407ECC80* pArray);   // 0x0000000140F0A650
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140EDE340
void* sub_0000000140EDE340(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417AFCB8;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x18) = vt_DerivedSecond_140FBD990;
    sub_0000000140F0A650((SmallArray_00000001407ECC80*)(reinterpret_cast<char*>(pObject) + 0x30));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x18) = g_00000001417320E0;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014171B3F0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
