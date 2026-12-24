#include "D2R/Allocator.h"
extern const char g_0000000141668D38[];   // 0x0000000141668D38
struct Buffers_140778F40;
void sub_0000000140778F40(Buffers_140778F40* pThis);   // 0x0000000140778F40
extern const char g_0000000141645A60[];   // 0x0000000141645A60

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140778ED0
void* sub_0000000140778ED0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141668D38;
    sub_0000000140778F40((Buffers_140778F40*)(reinterpret_cast<char*>(pObject) + 0x40));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141645A60;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
