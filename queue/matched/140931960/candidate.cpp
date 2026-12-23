#include "D2R/Allocator.h"
extern const char g_000000014175DE30[];   // 0x000000014175DE30
extern const char g_000000014175D160[];   // 0x000000014175D160
struct Loader_140EE3860
{
    ~Loader_140EE3860();   // 0x0000000140EE3860
};
struct Object_14093C940
{
    ~Object_14093C940();   // 0x000000014093A1D0
};

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140931960
void* sub_0000000140931960(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014175DE30;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_000000014175D160;
    ((Loader_140EE3860*)(reinterpret_cast<char*>(pObject) + 0x5F0))->~Loader_140EE3860();
    ((Object_14093C940*)pObject)->~Object_14093C940();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
