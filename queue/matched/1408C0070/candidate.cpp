#include "D2R/Allocator.h"
extern const char g_0000000141670300[];   // 0x0000000141670300
extern const char g_00000001416707C0[];   // 0x00000001416707C0
struct Loader_140E5F590
{
    ~Loader_140E5F590();   // 0x0000000140E5F590
};
struct Object_1408CB000
{
    ~Object_1408CB000();   // 0x00000001408C8210
};

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001408C0070
void* sub_00000001408C0070(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141670300;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_00000001416707C0;
    ((Loader_140E5F590*)(reinterpret_cast<char*>(pObject) + 0x5D8))->~Loader_140E5F590();
    ((Object_1408CB000*)pObject)->~Object_1408CB000();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
