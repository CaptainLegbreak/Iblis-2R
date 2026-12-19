#include "D2R/Allocator.h"
extern const char g_000000014175D310[];   // 0x000000014175D310
extern const char g_000000014175D908[];   // 0x000000014175D908
void sub_0000000140EE3860(void* p0);   // 0x0000000140EE3860
void sub_0000000140939A80(void* p0);   // 0x0000000140939A80

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001409318E0
void* sub_00000001409318E0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014175D310;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_000000014175D908;
    sub_0000000140EE3860(reinterpret_cast<char*>(pObject) + 0x5D8);
    sub_0000000140939A80(pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
