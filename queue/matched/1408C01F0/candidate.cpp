#include "D2R/Allocator.h"
extern const char g_0000000141670170[];   // 0x0000000141670170
extern const char g_00000001416701D0[];   // 0x00000001416701D0
struct Loader_140E5F590
{
    ~Loader_140E5F590();   // 0x0000000140E5F590
};
struct Object_1408CB190
{
    ~Object_1408CB190();   // 0x00000001408C99B0
};

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001408C01F0
void* sub_00000001408C01F0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141670170;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_00000001416701D0;
    ((Loader_140E5F590*)(reinterpret_cast<char*>(pObject) + 0x4D0))->~Loader_140E5F590();
    ((Object_1408CB190*)pObject)->~Object_1408CB190();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
