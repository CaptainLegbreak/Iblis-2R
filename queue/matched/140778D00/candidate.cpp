#include "D2R/Allocator.h"
extern const char g_0000000141668D80[];   // 0x0000000141668D80
struct Object_140778D70
{
    ~Object_140778D70();   // 0x0000000140778D70
};
extern const char g_0000000141645A60[];   // 0x0000000141645A60

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140778D00
void* sub_0000000140778D00(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141668D80;
    ((Object_140778D70*)(reinterpret_cast<char*>(pObject) + 0x40))->~Object_140778D70();
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141645A60;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
