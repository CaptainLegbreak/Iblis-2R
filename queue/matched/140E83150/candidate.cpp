#include "D2R/Allocator.h"
extern const char g_00000001416C2640[];   // 0x00000001416C2640
struct Object_140E831C0
{
    ~Object_140E831C0();   // 0x0000000140E831C0
};
extern const char g_0000000141645A60[];   // 0x0000000141645A60

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140E83150
void* sub_0000000140E83150(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001416C2640;
    ((Object_140E831C0*)(reinterpret_cast<char*>(pObject) + 0x40))->~Object_140E831C0();
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141645A60;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
