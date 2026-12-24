#include "D2R/Allocator.h"
extern const char g_0000000141670FC8[];   // 0x0000000141670FC8
extern const char g_00000001416702D0[];   // 0x00000001416702D0
struct Loader_140E5F590
{
    ~Loader_140E5F590();   // 0x0000000140E5F590
};
struct Object_1408CB0D0
{
    ~Object_1408CB0D0();   // 0x00000001408C8960
};

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001408C00F0
void* sub_00000001408C00F0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141670FC8;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_00000001416702D0;
    ((Loader_140E5F590*)(reinterpret_cast<char*>(pObject) + 0x5F0))->~Loader_140E5F590();
    ((Object_1408CB0D0*)pObject)->~Object_1408CB0D0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
