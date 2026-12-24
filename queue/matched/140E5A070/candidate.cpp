#include "D2R/Allocator.h"
extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
struct SmallArray_000000014077BB60;
void sub_0000000140E86320(SmallArray_000000014077BB60* pArray);   // 0x0000000140E86320
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern char g_000000014162FB10[];   // 0x000000014162FB10

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140E5A070
void* sub_0000000140E5A070(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001416C26B8;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x18) = vt_DerivedSecond_140F396C0;
    sub_0000000140E86320((SmallArray_000000014077BB60*)(reinterpret_cast<char*>(pObject) + 0x30));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x18) = g_0000000141645A60;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014162FB10;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
