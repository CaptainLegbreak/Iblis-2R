#include "D2R/Allocator.h"
extern const char g_000000014166FF58[];   // 0x000000014166FF58
extern const char g_0000000141670FB0[];   // 0x0000000141670FB0
struct Loader_140E5F590
{
    ~Loader_140E5F590();   // 0x0000000140E5F590
};
struct Object_1408CB1F0
{
    ~Object_1408CB1F0();   // 0x00000001408C9F90
};

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001408C09E0
void* sub_00000001408C09E0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014166FF58;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_0000000141670FB0;
    ((Loader_140E5F590*)(reinterpret_cast<char*>(pObject) + 0x330))->~Loader_140E5F590();
    ((Object_1408CB1F0*)pObject)->~Object_1408CB1F0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
