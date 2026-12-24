#include "D2R/Allocator.h"
struct Owner_140B8C1D0
{
    ~Owner_140B8C1D0();   // 0x0000000140B8C1D0
};
extern const char g_000000014169E900[];   // 0x000000014169E900
extern const char g_000000014169E980[];   // 0x000000014169E980

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140BFD730
void* sub_0000000140BFD730(void* pObject, unsigned int nFlags)
{
    ((Owner_140B8C1D0*)(reinterpret_cast<char*>(pObject) + 0x18))->~Owner_140B8C1D0();
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_000000014169E900;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014169E980;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
