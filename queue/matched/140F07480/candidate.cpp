#include "D2R/Allocator.h"
extern const char g_00000001417AFC40[];   // 0x00000001417AFC40
struct Object_140F074F0
{
    ~Object_140F074F0();   // 0x0000000140F074F0
};
extern const char g_00000001417320E0[];   // 0x00000001417320E0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140F07480
void* sub_0000000140F07480(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417AFC40;
    ((Object_140F074F0*)(reinterpret_cast<char*>(pObject) + 0x40))->~Object_140F074F0();
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417320E0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
