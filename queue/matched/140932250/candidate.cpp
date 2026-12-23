#include "D2R/Allocator.h"
extern const char g_000000014175CF58[];   // 0x000000014175CF58
extern const char g_000000014175DD40[];   // 0x000000014175DD40
struct Loader_140EE3860
{
    ~Loader_140EE3860();   // 0x0000000140EE3860
};
struct Object_14093CA60
{
    ~Object_14093CA60();   // 0x000000014093B800
};

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140932250
void* sub_0000000140932250(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014175CF58;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_000000014175DD40;
    ((Loader_140EE3860*)(reinterpret_cast<char*>(pObject) + 0x330))->~Loader_140EE3860();
    ((Object_14093CA60*)pObject)->~Object_14093CA60();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
