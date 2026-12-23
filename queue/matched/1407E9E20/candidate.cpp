#include "D2R/Allocator.h"
extern const char g_0000000141755EA0[];   // 0x0000000141755EA0
struct Object_1407E9E90
{
    ~Object_1407E9E90();   // 0x00000001407E9E90
};
extern const char g_00000001417320E0[];   // 0x00000001417320E0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001407E9E20
void* sub_00000001407E9E20(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141755EA0;
    ((Object_1407E9E90*)(reinterpret_cast<char*>(pObject) + 0x40))->~Object_1407E9E90();
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417320E0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
